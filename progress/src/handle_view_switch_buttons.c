s32 screen_fade_active();
extern char D_228A8C[];
extern char D_25EB34[];
extern s32 D_8002C0F0;
extern s8 gCurrentViewChanged;
extern s32 gInputPressed;
extern s16 gCameraMotionsBlockingViewSwitch;
extern s32 D_80030E34;
extern u8 D_80031211;
extern f32 gTransitionRadiusSq;
extern s32 D_800458F0;
extern s32 *gCurrentView;
extern s32 gPadPressed;
extern s32 D_800590C4;
extern s32 *gPreviousView;
extern s32 gLevelId;
extern s32 gCameraModeIndex;
extern s16 gCameraMotionId;
extern u16 gCameraMotionMode;
extern s32 gFreezeUpdates;
void handle_view_switch_buttons(void)
{
  s32 *temp_a0;
  s16 *var_v1;
  u32 var_a0;
  int needle;
  if ((D_8002C0F0 & 0x800) && (D_800590C4 & 0x8000))
  {
    D_80031211 ^= 1;
  }
  if (((((((((((gPadPressed & 0x1000) || (0x2000 & gInputPressed)) && (gLevelId != 0x14)) && (D_80030E34 < 3)) && (!(gCameraMotionMode & 4))) && (D_800458F0 == 0)) && (((gCameraModeIndex == 0) || (gCameraModeIndex == 6)) || (gCameraModeIndex == 2))) && (!(gFreezeUpdates & 0xFFFF00FF))) && (D_80030E34 < 3)) && (!(screen_fade_active() & 0xFF))) && ((var_a0 = 0, gTransitionRadiusSq == (*((f32 *) 0x20A1A0)))))
  {
    needle = gCameraMotionId;
    var_v1 = &gCameraMotionsBlockingViewSwitch;
    while (var_a0 < 0xAU)
    {
      if (needle == (*var_v1))
      {
        goto done;
      }
      var_a0 += 1;
      var_v1 += 1;
    }

    if (gPadPressed & 0x1000)
    {
      gCurrentViewChanged = 1;
      temp_a0 = gCurrentView;
      gCurrentView = (s32 *) D_228A8C;
      gPreviousView = temp_a0;
    }
    else
      if (gInputPressed & 0x2000)
    {
      gCurrentViewChanged = 1;
      gCurrentView = (s32 *) D_25EB34;
    }
    done:
    ;
  }
}

