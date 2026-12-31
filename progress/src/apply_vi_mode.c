/* adapted from similar verified C in osViSetMode in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to apply_vi_mode in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
/* identical to apply_vi_mode in V-RALLY (matched), with its names changed by decompdecomp */
/* identical to func_8008F260 in V-RALLY (matched), with its names changed by decompdecomp */

s32 __osDisableInt();
s32 __osRestoreInt();
extern void *gOsViContext;
/**
 * Installs a new VI mode (libultra osViSetMode): with interrupts disabled, stores mode at
 * gOsViContext+8, sets the context's halfword at +0 to 1, and copies the mode's word at +4 into
 * context+0xC, then restores interrupts. The extra savedMode argument to __osRestoreInt is a dead
 * register pass-through kept for the match.
 */
void apply_vi_mode(void *mode)
{
  void *savedMode;
  void **modeSlot;
  char *context;
  s32 savedInterruptMask;
  void *unusedTemp;
  savedInterruptMask = __osDisableInt();
  context = (char *) gOsViContext;
  *((void **) (((char *) gOsViContext) + 8)) = mode;
  ;
  modeSlot = (void **) (((char *) gOsViContext) + 8);
  *((s16 *) (context + 0)) = 1;
  savedMode = *modeSlot;
  *((s32 *) (context + 0xC)) = (s32) (*((s32 *) (((char *) (*modeSlot)) + 4)));
  __osRestoreInt(savedInterruptMask, savedMode);
}

