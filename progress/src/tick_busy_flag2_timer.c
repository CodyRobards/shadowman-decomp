extern s32 gFrameCounters[];
extern s32 gScriptBusyFlags[];
/**
 * Tick script busy flag 2's timer: while busyFlags[2] is set, subtract this
 * frame's tick count (gFrameCounters[1]) from the timer word at
 * gScriptBusyFlags+0x2C (index 11), and clear flag 2 once the timer goes
 * negative. Called each frame by update_and_check_busy_flags.
 */
void tick_busy_flag2_timer(void)
{
  s32 *busyFlags = gScriptBusyFlags;
  /* Timer word is busyFlags[11] (+0x2C); the split offsets (0xDD-0xD2=11)
   * are the form the ROM compiles from, so keep them as they are. */
  s32 *timerBase = busyFlags - 0xD2;
  if (busyFlags[2] == 1)
  {
    s32 timerValue = timerBase[0xDD];
    timerValue -= gFrameCounters[1];
 do { timerBase[0xDD] = timerValue; } while (0);
    if (timerValue < 0)
    {
      busyFlags[2] = 0;
    }
  }
}
