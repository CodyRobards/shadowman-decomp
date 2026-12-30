extern s32 gFrameCounters[];
extern s32 gScriptBusyFlags[];
extern s32 D_8007C2CC;
void tick_busy_flag2_timer(void)
{
  s32 *p = gScriptBusyFlags;
  s32 *q = p - 0xD2;
  if (p[2] == 1)
  {
    s32 v = q[0xDD];
    v -= gFrameCounters[1];
 do { q[0xDD] = v; } while (0);
    if (v < 0)
    {
      p[2] = 0;
    }
  }
}

