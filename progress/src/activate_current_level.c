s32 send_audio_sound_request(s32, s32, s32, s32);
s32 noop_level_transition_hook(void);
s32 alloc_transition_buffers(void);
s32 reset_active_entities(void *);
s32 call_linked_list_callbacks(s32);
s32 update_active_camera(void);
s32 debug_trace_stub(s32 *);
s32 set_active_model(s32, s8, s32);
extern s32 D_20A068;
extern s32 D_25D6EC;
extern s8 gCurrentViewChanged;
extern s32 D_800305B0;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern s32 *gCurrentView;
extern void *gCurrentLevel;
extern s32 gObjectList;
extern s32 *gView;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 gLevelObjectListHead;
extern s32 gMode1Camera;
extern s8 gSceneObjectId;
extern s8 gMaxVertexRangeLocked;
extern u8 gGameMode;

/**
 * Activates the current level during level start: stops the looping sound unless game mode is 5, sets
 * the active model, installs the level's entity pool (when present) and resets the active entities,
 * allocates the transition buffers, then switches to the new current view and mode-1 camera and
 * updates the camera.
 */
void activate_current_level(void) {
    s32 entityPool;

    debug_trace_stub(&D_20A068);
    noop_level_transition_hook();
    if (gGameMode != 5) {
        send_audio_sound_request(0, -1, 1, 0x7F);
    }
    D_800305B0 = 0;
    set_active_model(gObjectList, gSceneObjectId, 1);
    entityPool = *(s32 *)((char *)gCurrentLevel + 0x10);
    if (entityPool != 0) {
        gEntityPool = entityPool;
        gEntityPoolCount = *(s16 *)((char *)gCurrentLevel + 0x1C);
        reset_active_entities(gCurrentLevel);
    }
    if (gCameraSlotCounter >= 3 && gSavedCameraSlotCounter < 4) {
        gCameraSlotCounter = gSavedCameraSlotCounter;
    }
    alloc_transition_buffers();
    gMaxVertexRangeLocked = 1;
    gCurrentViewChanged = 1;
    gCurrentView = &D_25D6EC;
    call_linked_list_callbacks(gLevelObjectListHead);
    gView = &gMode1Camera;
    gSavedCameraSlotCounter = gCameraSlotCounter;
    update_active_camera();
}
