typedef struct { s32 w[20]; } S_80103170_Blk;
extern S_80103170_Blk *gCurrentViMode;
extern S_80103170_Blk gCurrentViModeRegs;
extern s32 D_80000300;
extern s16 D_8001E404[];
extern char gOsViModes[];
void apply_vi_mode(void *);
void osViBlack(s32);
void restore_vi_mode_and_black(void)
{
  if (gCurrentViMode != 0)
  {
    *gCurrentViMode = gCurrentViModeRegs;
  }
  apply_vi_mode(gOsViModes + (D_8001E404[D_80000300] * 0x50));
  osViBlack(1);
}

