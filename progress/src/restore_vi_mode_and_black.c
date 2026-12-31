typedef struct { s32 w[20]; } S_80103170_Blk;
extern S_80103170_Blk *gCurrentViMode;
extern S_80103170_Blk gCurrentViModeRegs;
extern s32 gOsTvType;
extern s16 gViModeIndexByTvType[];
extern char gOsViModes[];
void apply_vi_mode(void *);
void osViBlack(s32);
/**
 * Restore the saved VI mode registers (if a current mode is set) from gCurrentViModeRegs, reapply the
 * VI mode selected for the detected TV type (gOsTvType via gViModeIndexByTvType), then blank the
 * display with osViBlack(1). Called when switching video modes/resolutions.
 */
void restore_vi_mode_and_black(void)
{
  if (gCurrentViMode != 0)
  {
    *gCurrentViMode = gCurrentViModeRegs;
  }
  apply_vi_mode(gOsViModes + (gViModeIndexByTvType[gOsTvType] * 0x50));
  osViBlack(1);
}

