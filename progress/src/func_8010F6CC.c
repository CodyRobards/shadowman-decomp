s32 handle_sound_event(void *, s32);
s32 alEvtqNextEvent(void *, void *);
s32 queue_timed_event(void *, s16 *, s32);
s32 func_8010F6CC(void *arg0)
{
  struct { s16 frame; volatile s32 pad[3]; } a;
  s32 ret;
  s16 *temp;
  for (;;)
  {
    u8 *p = (u8 *) arg0;
    temp = (s16 *) (p + 0x28);
    if ((*temp) == 5)
    {
      a.frame = 5;
      queue_timed_event(p + 0x14, &a.frame, *((s32 *) (p + 0x48)));
    }
    else
    {
      handle_sound_event(arg0, (s32) (p + 0x28));
    }
    ret = alEvtqNextEvent(p + 0x14, p + 0x28);
    *((s32 *) (p + 0x4C)) = ret;
    if (*((s32 *) (p + 0x4C)) != 0)
    {
      *((s32 *) (p + 0x50)) += *((s32 *) (p + 0x4C));
      return *((s32 *) (p + 0x4C));
    }
  }
}

