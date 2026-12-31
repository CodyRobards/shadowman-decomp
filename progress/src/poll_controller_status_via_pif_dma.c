typedef struct 
{
  u16 type;
  u8 status;
  u8 errno;
} ControllerStatus;
extern u8 gControllerCount;
extern u8 gPifReadBuffer[];
s32 prepare_pif_controller_read(s32);
void parse_pif_controller_read_buffer();
void init_si_queue_and_wait();
void release_pad_read_lock();
s32 __osSiRawStartDma();
s32 receive_message(s32, s32 *, s32);
inline static int channels_incomplete(s32 channelIndex, u8 controllerCount)
{
  return channelIndex != controllerCount;
}

/**
 * Polls controller status through the PIF/SI: prepares the read buffer,
 * DMA-transfers it both ways waiting on the message queue, and parses the
 * replies, retrying while any channel lacks status bit 4 (at most three
 * attempts). It then writes to *pattern the mask of channels with no error
 * and status bit 1 set, releases the pad-read lock, and returns the last
 * DMA start result.
 */
s32 poll_controller_status_via_pif_dma(s32 queue, u8 *pattern)
{
  s32 dmaResult;
  s32 message;
  s32 channelIndex;
  s32 connectedMask = 0;
  u8 rawPattern;
  ControllerStatus statuses[4];
  s32 attemptsLeft = 3;
  u8 *pifBuffer;
  init_si_queue_and_wait();
  pifBuffer = gPifReadBuffer;
  do
  {
    prepare_pif_controller_read(0);
    __osSiRawStartDma(1, pifBuffer);
    receive_message(queue, &message, 1);
    dmaResult = __osSiRawStartDma(0, pifBuffer);
    receive_message(queue, &message, 1);
    parse_pif_controller_read_buffer(&rawPattern, statuses);
    for (channelIndex = 0; channelIndex < gControllerCount; channelIndex++)
    {
      if (!(statuses[channelIndex].status & 4))
      {
        attemptsLeft--;
        break;
      }
    }

    if (channels_incomplete(channelIndex, gControllerCount))
    {
      continue;
    }
    attemptsLeft = 0;
  }
  while (attemptsLeft > 0);
  for (channelIndex = 0; channelIndex < gControllerCount; channelIndex++)
  {
    if ((statuses[channelIndex].errno == 0) && (statuses[channelIndex].status & 1))
    {
      connectedMask |= 1 << channelIndex;
    }
  }

  release_pad_read_lock();
  *pattern = connectedMask;
  return dmaResult;
}
