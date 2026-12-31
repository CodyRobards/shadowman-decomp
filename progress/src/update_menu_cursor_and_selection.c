extern void set_slot_actor();
extern void request_actor_scene(s32, s32, s32);
extern void init_effect_channel(s32, s32);
extern void call_effect_channel_handler(s32, s32);
extern void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 D_25D6EC;
extern s32 gMainView;
extern s32 D_25FB40;
extern s8 gCurrentViewChanged;
extern s32 gInputPressed;
typedef struct { s32 a; s32 b; } Pair;
extern u8 gActorSlots[];
extern s32 gCameraSnapFrames;
extern s32 gPendingTransitionIndex;
extern Pair gQueuedActors;
extern s16 gQueuedInput;
extern s32 *gCurrentView;
extern u8 menuCursorCol;
extern u8 menuCursorRow;
extern u8 menuSelection;
extern s32 *gPendingView;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s8 D_80075F22;
extern u8 gEffectState[];
typedef struct { u8 pad[2]; u8 flag; u8 rest[25]; } Ent;
extern Ent menuEntries[];
/**
 * Menu-frame input handling between update_input_state and draw_menu_screen: d-pad bits move a 4-column
 * by 5-row cursor (and the linear selection index) with wraparound, and an action button (bits 8-10)
 * confirms the selection — for entries below 0x11 with a set flag it records the choice, queues actor
 * slots, swaps actors/scenes, starts the camera motion and effect channel, and clears input; selection
 * 0x13 instead only sets the alternate transition pointers.
 */
void update_menu_cursor_and_selection(void)
{
  if (gInputPressed & 4) {
    if (menuCursorCol != 0) { menuCursorCol -= 1; menuSelection -= 1; }
    else { menuCursorCol = 3; menuSelection += 3; }
  } else if (gInputPressed & 8) {
    if (menuCursorCol < 3U) { menuCursorCol += 1; menuSelection += 1; }
    else { menuCursorCol = 0; menuSelection -= 3; }
  }
  if (gInputPressed & 1) {
    if (menuCursorRow != 0) { menuCursorRow -= 1; menuSelection -= 4; }
    else { menuCursorRow = 4; menuSelection += 0x10; }
  } else if (gInputPressed & 2) {
    if (menuCursorRow < 4U) { menuCursorRow += 1; menuSelection += 4; }
    else { menuCursorRow = 0; menuSelection -= 0x10; }
  }
  if (gInputPressed & 0x700) {
    if (menuSelection < 0x11U) {
      if (menuEntries[menuSelection].flag != 0) {
        gPendingTransitionIndex = menuSelection;
        {
          u8 *actorSlotsBase = gActorSlots;
          gQueuedActors.a = *(s32 *)(actorSlotsBase + 4);
          gQueuedActors.b = *(s32 *)(actorSlotsBase + 0x14);
        }
        set_slot_actor(-1, 1);
        request_actor_scene(-1, 1, 0);
        set_slot_actor(-1, 0);
        request_actor_scene(-1, 0, 0);
        set_slot_actor(0x1D, 1);
        request_actor_scene(0x1D, 1, 0);
        gEffectState[0x23] = 1;
        D_80075F22 = 0;
        init_effect_channel(1, 1);
        start_motion(&gCamera, &gCameraMotion, 0x87, 0xA, 0x28, 2);
        gCameraSnapFrames = 4;
        gAltViewActive = 0;
        gCameraModeIndex = 0;
        gCameraSnapFrames = 1;
        gEffectState[0x20] = 1;
        gQueuedInput = 0;
        gInputPressed = 0;
        call_effect_channel_handler(4, -0x7530);
        gPendingView = &D_25D6EC;
        gCurrentViewChanged = 1;
        gCurrentView = &D_25FB40;
      }
    } else if (menuSelection == 0x13) {
      gPendingView = &gMainView;
      gCurrentViewChanged = 1;
      gCurrentView = &D_25FB40;
    }
  }
}

