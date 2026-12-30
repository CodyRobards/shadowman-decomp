typedef struct 
{
  u16 type;
  u8 status;
  u8 errno;
} CS;
extern u8 gControllerCount;
extern u8 gPifReadBuffer[];
s32 func_802DDA6C(s32);
void func_802DDB08();
void init_si_queue_and_wait();
void releasePadReadLock();
s32 __osSiRawStartDma();
s32 receiveMessage(s32, s32 *, s32);
inline static int inline_fn(s32 arg0, u8 arg1)
{
  return arg0 != arg1;
}

s32 func_802DD8F0(s32 queue, u8 *pattern)
{
  s32 ret;
  s32 dummy;
  s32 channel;
  s32 cntrlrs = 0;
  u8 bitpattern;
  CS data[4];
  s32 crap = 3;
  u8 *pif;
  init_si_queue_and_wait();
  pif = gPifReadBuffer;
  do
  {
    func_802DDA6C(0);
    __osSiRawStartDma(1, pif);
    receiveMessage(queue, &dummy, 1);
    ret = __osSiRawStartDma(0, pif);
    receiveMessage(queue, &dummy, 1);
    func_802DDB08(&bitpattern, data);
    for (channel = 0; channel < gControllerCount; channel++)
    {
      if (!(data[channel].status & 4))
      {
        crap--;
        break;
      }
    }

    if (inline_fn(channel, gControllerCount))
    {
      continue;
    }
    crap = 0;
  }
  while (crap > 0);
  for (channel = 0; channel < gControllerCount; channel++)
  {
    if ((data[channel].errno == 0) && (data[channel].status & 1))
    {
      cntrlrs |= 1 << channel;
    }
  }

  releasePadReadLock();
  *pattern = cntrlrs;
  return ret;
}

