extern s32 motorDataReady[];
extern u8 motorOffPifRam[];
extern u8 gPifReadBuffer[];
extern u8 gPifCommandType;
extern u8 motorOffData[];
void receive_message(s32, s32, s32);
u8 pfs_data_crc(void *);
void init_si_queue_and_wait(void);
void release_pad_read_lock(void);
void __osSiRawStartDma(s32, void *);

/* Controller-pak state handed in by the callers: the SI message queue to wait
 * on and this pak's controller channel (0-3). */
typedef struct {
    s32 pad0;
    s32 mesgQueue;
    s32 channel;
} PakMotorState;

/* One channel's reply block copied out of the PIF read-back buffer: the
 * status byte at +2 (error in the top bits) and the data CRC at +0x26. */
typedef struct {
    u8 pad0[2];
    u8 status;
    u8 pad3[0x23];
    u8 crc;
    u8 pad27;
} PifReply;

/**
 * Sends the prebuilt motor-off PIF command for this pak's channel (the
 * controller pak's rumble motor block at motorOffPifRam + channel*64 by SI
 * DMA), reads the PIF reply back into gPifReadBuffer, and checks this
 * channel's reply: its CRC must match the expected motorOffData. Returns 5
 * if the channel has no data ready, 4 on a CRC mismatch, otherwise the reply
 * status extracted from the status byte. The motor-on twin is set_controller_motor_on.
 */
u32 set_controller_motor_off(PakMotorState *pak)
{
  PifReply reply;
  u8 *p = gPifReadBuffer;
  s32 i;
  u32 result;

  if (motorDataReady[pak->channel] == 0)
    return 5;
  init_si_queue_and_wait();
  gPifCommandType = 3;
  __osSiRawStartDma(1, motorOffPifRam + (pak->channel << 6));
  receive_message(pak->mesgQueue, 0, 1);
  __osSiRawStartDma(0, p);
  receive_message(pak->mesgQueue, 0, 1);
  if (pak->channel != 0)
  {
    for (i = 0; i < pak->channel; i++)
      p++;
  }
  reply = *(PifReply *)p;
  result = (reply.status & 0xC0) >> 4;
  if (result == 0 && pfs_data_crc(motorOffData) != reply.crc)
    result = 4;
  release_pad_read_lock();
  return result;
}
