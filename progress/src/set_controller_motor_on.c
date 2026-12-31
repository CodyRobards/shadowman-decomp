/* identical to set_controller_motor_off (matched), with its names changed by decompdecomp */
extern s32 motorDataReady[];
extern u8 motorOnPifRam[];
extern u8 gPifReadBuffer[];
extern u8 gPifCommandType;
extern u8 motorOnData[];
void receive_message(s32, s32, s32);
u8 pfs_data_crc(void *);
void init_si_queue_and_wait(void);
void release_pad_read_lock(void);
void __osSiRawStartDma(s32, void *);

typedef struct { u8 b[0x28]; } Blk;

/**
 * Turns the rumble motor on for one controller channel: sends the motor-on PIF packet for padState[2],
 * reads the pak response back, and returns the status extracted from it (5 if the channel has no motor
 * data ready, 4 on a CRC mismatch when the status is zero). The twin of set_controller_motor_off.
 */
u32 set_controller_motor_on(s32 *padState)
{
  Blk pakResponse;
  u8 *pifReadPtr = gPifReadBuffer;
  s32 channel;
  u32 result;

  if (motorDataReady[padState[2]] == 0)
    return 5;
  init_si_queue_and_wait();
  gPifCommandType = 3;
  __osSiRawStartDma(1, motorOnPifRam + (padState[2] << 6));
  receive_message(padState[1], 0, 1);
  __osSiRawStartDma(0, pifReadPtr);
  receive_message(padState[1], 0, 1);
  if (padState[2] != 0)
  {
    for (channel = 0; channel < padState[2]; channel++)
      pifReadPtr++;
  }
  pakResponse = *(Blk *)pifReadPtr;
  result = (pakResponse.b[2] & 0xC0) >> 4;
  if (result == 0 && pfs_data_crc(motorOnData) != pakResponse.b[0x26])
    result = 4;
  release_pad_read_lock();
  return result;
}
