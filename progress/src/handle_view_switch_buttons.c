s32 screen_fade_active();
extern char D_228A8C[];
extern char gMainView[];
extern s32 gSystemFlags;
extern s8 gCurrentViewChanged;
extern s32 gInputPressed;
extern s16 gCameraMotionsBlockingViewSwitch;
extern s32 gCameraSlotCounter;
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
/**
 * Called at the end of the frame update: toggles a byte that suppresses actor logic updates when a
 * flagged button combination is held, and, if either of two buttons is newly pressed and the
 * camera/transition guards pass (level, camera mode and motion, no fade or freeze), switches the
 * current screen view to a ROM view — saving the old view for later restore on the first button, or
 * returning to the main view on the second — unless the current camera motion is on the blocking list.
 */
void handle_view_switch_buttons(void)
{
  s32 *previousView;
  s16 *blockedMotion;
  u32 index;
  int currentMotionId;
  if ((gSystemFlags & 0x800) && (D_800590C4 & 0x8000))
  {
    D_80031211 ^= 1;
  }
  if (((((((((((gPadPressed & 0x1000) || (0x2000 & gInputPressed)) && (gLevelId != 0x14)) && (gCameraSlotCounter < 3)) && (!(gCameraMotionMode & 4))) && (D_800458F0 == 0)) && (((gCameraModeIndex == 0) || (gCameraModeIndex == 6)) || (gCameraModeIndex == 2))) && (!(gFreezeUpdates & 0xFFFF00FF))) && (gCameraSlotCounter < 3)) && (!(screen_fade_active() & 0xFF))) && ((index = 0, gTransitionRadiusSq == (*((f32 *) 0x20A1A0)))))
  {
    currentMotionId = gCameraMotionId;
    blockedMotion = &gCameraMotionsBlockingViewSwitch;
    while (index < 0xAU)
    {
      if (currentMotionId == (*blockedMotion))
      {
        goto done;
      }
      index += 1;
      blockedMotion += 1;
    }

    if (gPadPressed & 0x1000)
    {
      gCurrentViewChanged = 1;
      previousView = gCurrentView;
      gCurrentView = (s32 *) D_228A8C;
      gPreviousView = previousView;
    }
    else
      if (gInputPressed & 0x2000)
    {
      gCurrentViewChanged = 1;
      gCurrentView = (s32 *) gMainView;
    }
    done:
    ;
  }
}
