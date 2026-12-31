s32 send_audio_sound_request(s32, s32, s32, s32);
s32 wait_pi_dma_done();
s32 send_channel_stop_message();
s32 receive_reply_is_zero(s32 *);
s32 init_viewport_rect(s32 *, f32, f32, f32, f32, f32, f32);
s32 start_motion(s32 *, s32 *, s32, s32, s32, s32);
s32 set_slot_actor();
extern s32 D_2D6340;
extern s32 gSystemFlags;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s8 gCurrentViewChanged;
extern s32 D_8002DBD4;
extern s32 D_8002DBE4;
extern s32 gCameraSnapFrames;
extern s32 gQueuedActors;
extern s32 D_80044E88;
extern s32 D_800458F0;
extern s8 gScriptFadeActive;
extern s32 gScriptFadeValue;
extern s32 D_80045F80;
extern s32 gFrameRawTickCount;
extern u16 D_8004DF18;
extern s32 *gCurrentView;
extern s32 D_8006A504;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
extern void *D_80075510;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s8 gSceneObjectId;
extern s32 gCameraOffset;
extern s32 gExternalMotion;
extern s32 gMotionImpulse;
extern s8 D_8007BF40;
extern s32 D_8007BF48;
extern s32 D_8007C140;
extern s32 gCameraOffsetTimerX;
extern s32 gCameraOffsetTimerY;
extern s32 gCameraOffsetTimerZ;
extern s32 gCameraOffsetX;
extern s32 gCameraOffsetY;
extern s32 gCameraOffsetZ;
extern u8 gGameMode;
extern s32 gSaveMenuState;

/**
 * Resets the camera and actor state for a newly loaded scene: clears the alt view and camera motion
 * vectors, snapshots the current view pointer, camera mode, scene object and asset id into the scene
 * state, clears both actor slots and restarts the camera motions in slots 0 and 1, sets up the
 * full-screen viewport rect, zeroes the following scene-state fields, waits for the PI DMA, optionally
 * queues a sound, and flags the scene ready (returns 1).
 */
s32 init_camera_for_new_scene(void) {
    void *sceneState;
    s32 assetId;
    u16 assetIdRaw;
    s32 *savedViewPtr;
    u32 sceneObjectId;
    s32 cameraMode;

    if (gAltViewActive != 0) {
        gAltViewActive = 0;
        gCameraModeIndex = 0;
        gCameraSnapFrames = 1;
    }
    D_80045F80 = 0;
    gCameraOffsetX = 0;
    gCameraOffsetY = 0;
    gCameraOffsetZ = 0;
    gCameraOffsetTimerX = 0;
    gCameraOffsetTimerY = 0;
    gCameraOffsetTimerZ = 0;
    (*(s32 *)((s8 *)&gExternalMotion + 0)) = 0;
    (*(s32 *)((s8 *)&gExternalMotion + 4)) = 0;
    (*(s32 *)((s8 *)&gExternalMotion + 8)) = 0;
    (*(s32 *)((s8 *)&gMotionImpulse + 0)) = 0;
    (*(s32 *)((s8 *)&gMotionImpulse + 4)) = 0;
    (*(s32 *)((s8 *)&gMotionImpulse + 8)) = 0;
    (*(s32 *)((s8 *)&gCameraOffset + 0)) = 0;
    (*(s32 *)((s8 *)&gCameraOffset + 4)) = 0;
    (*(s32 *)((s8 *)&gCameraOffset + 8)) = 0;
    D_8006A504 = 0;
    savedViewPtr = gCurrentView;
    cameraMode = *(volatile s32 *)&gCameraModeIndex;
    (*(s32 **)((s8 *)&D_8007BF48 + 0)) = savedViewPtr;
    sceneObjectId = *(s8 *)&gSceneObjectId;
    (*(s32 *)((s8 *)&D_8007BF48 + 8)) = sceneObjectId;
    assetIdRaw = *(volatile u16 *)&D_8004DF18;
    (*(s32 *)((s8 *)&D_8007BF48 + 0xC)) = (s32)(s16)assetIdRaw;
    (*(s32 *)((s8 *)&D_8007BF48 + 4)) = cameraMode;
    if ((D_8002DBD4 != -1) && (D_8002DBD4 != 0x1D)) {
        gQueuedActors = D_8002DBD4;
    }
    if ((D_8002DBE4 != -1) && (D_8002DBE4 != 0x1D)) {
        D_80044E88 = D_8002DBE4;
    }
    set_slot_actor(-1, 0);
    set_slot_actor(-1, 1);
    start_motion(&gCamera, &gCameraMotion, -1, 0xA, 0, 0);
    start_motion(&gCamera, &gCameraMotion, -1, 0xA, 0, 1);
    init_viewport_rect(&D_8007C140, 0.0f, 0.0f, (f32) gScreenWidth, (f32) gScreenHeight, (*(f32 *)((s8 *)&gSystemFlags + 4)), *(f32 *)0x218A48);
    sceneState = (void *)((s8 *)&D_8007C140 - 0x1E8);
    (*(s16 *)((s8 *)D_80075510 + 0x16)) = 1;
    (*(s8 *)((s8 *)sceneState + 0x388)) = 1;
    (*(s32 *)((s8 *)sceneState + 0x340)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x344)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x370)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x348)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x34C)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x350)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x358)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x378)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x380)) = 0;
    (*(s8 *)((s8 *)sceneState + 0x389)) = 0;
    (*(s32 *)((s8 *)sceneState + 0x384)) = -1;
    (*(s32 *)((s8 *)sceneState + 0x36C)) = (s32) ((*(s32 *)((s8 *)sceneState + 4)) + 4);
    wait_pi_dma_done();
    assetId = (s16) *(volatile u16 *) &D_8004DF18;
    if ((assetId != 0xF) && ((s16) *(volatile u16 *) &D_8004DF18 != 0x10) && (gGameMode != 5)) {
        send_audio_sound_request(0x28, -1, 1, 0x7F);
    }
    gScriptFadeActive = 0;
    gScriptFadeValue = 0;
    D_800458F0 = 1;
    gCurrentViewChanged = 1;
    gCurrentView = &D_2D6340;
    D_8007BF40 = 0;
    gFrameRawTickCount = 0;
    receive_reply_is_zero(&gSaveMenuState);
    send_channel_stop_message();
    return 1;
}
