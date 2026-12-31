typedef struct { s32 unk0; s32 savedCameraMode; } PairBF48;
typedef struct { s32 unk0; s32 slot0Request; u8 pad8[0xC]; s32 slot1Request; } SDBD0;
typedef struct { u8 pad[8]; s16 activeRequestSecond; s16 activeRequestFirst; } S75F58;
typedef struct { u8 pad[0x1A2]; s16 pendingIndex; } SC2A0;
typedef struct { u8 pad[0x16]; s16 state; u8 pad18; s8 sceneObjectId; } S75510;
typedef struct { s32 unk0; u8 pad4[0x1E4]; f32 viewData[12]; } SBF58;
typedef struct { u8 pad[8]; void (*callback)(s32); u8 padC[8]; } SC440;
void send_audio_sound_request(s32, s16, s32, s32);
s32 is_music_playing_or_queued(void);
void wait_pi_dma_done(void);
void restore_default_camera_pointers(void);
void free_texture_heap_slots_for_owner(s32);
void sweep_texture_slots(s32);
void evict_model_cache_entry();
void request_actor_scene(s32, s32, s32);
void set_active_model(s32, s8, s32);
void clear_object_type_subobject_fields(void);
extern s8 gCurrentViewChanged;
extern SC2A0 gAcquiredObjectTable;
extern SDBD0 gActorSlots;
extern s32 D_8002DBD4;
extern s32 D_800458F0;
extern s32 gCurrentActorIndex;
extern s32 D_80045C40;
extern s32 gCurrentView;
extern const s32 gObjectList;
extern s32 D_8006A504;
extern f32 gMode1Camera[12];
extern s32 gCameraModeIndex;
extern S75510 *D_80075510;
extern S75510 D_800755C0;
extern S75F58 gSlotActorSaveRecord;
extern PairBF48 D_8007BF48;
extern s32 D_8007BF54;
extern s16 D_8007BF56;
extern s32 gScriptQueueState;
extern SC440 *gScriptActorEntries;
extern u8 gGameMode;

/**
 * Reloads the current scene when a script ends.
 *
 * Restores the view pointer, camera mode and scene object saved by
 * init_camera_for_new_scene in the D_8007BF48 record (its +0xC word,
 * also read as the s16 D_8007BF56, holds the saved music/asset id),
 * copies the saved 12-float view data at sceneState+0x1E8 to
 * gMode1Camera, then re-requests both actor scenes and waits for the
 * PI DMA. Pending camera requests that match the re-requested actors
 * are cleared, the camera pointers and the 20-entry table cleared by
 * restore_default_camera_pointers/clear_object_type_subobject_fields are reset, and any queued script state
 * is stopped (free_texture_heap_slots_for_owner) before sweep_texture_slots(1) runs.
 *
 * If no music is queued or playing (is_music_playing_or_queued() == 0) the saved
 * asset is restarted with music command 0x32, then cleared.
 * Finally the current actor's callback runs (with a second script
 * stop in game modes 4/5), and the pending entry indexed by
 * gAcquiredObjectTable+0x1A2 is freed unless it holds the 0x3F sentinel.
 * Always returns 1; callers drop the result.
 */
s32 reload_current_scene(void) {
    SBF58 *sceneState;
    void (*actorCallback)(s32);
    D_800458F0 = 0;
    D_8006A504 = 0;
    D_80045C40 = 0;
    gCurrentViewChanged = 1;
    D_80075510->state = 2;
    gCurrentView = D_8007BF48.unk0;
    gCameraModeIndex = D_8007BF48.savedCameraMode;
    set_active_model(gObjectList, D_800755C0.sceneObjectId, 1);
    sceneState = (SBF58 *)&gScriptQueueState;
    gMode1Camera[0] = sceneState->viewData[0];
    gMode1Camera[1] = sceneState->viewData[1];
    gMode1Camera[2] = sceneState->viewData[2];
    gMode1Camera[3] = sceneState->viewData[3];
    gMode1Camera[4] = sceneState->viewData[4];
    gMode1Camera[5] = sceneState->viewData[5];
    gMode1Camera[6] = sceneState->viewData[6];
    gMode1Camera[7] = sceneState->viewData[7];
    gMode1Camera[8] = sceneState->viewData[8];
    gMode1Camera[9] = sceneState->viewData[9];
    gMode1Camera[10] = sceneState->viewData[10];
    gMode1Camera[11] = sceneState->viewData[11];
    request_actor_scene(gActorSlots.slot0Request, 0, 0);
    request_actor_scene(gActorSlots.slot1Request, 1, 0);
    wait_pi_dma_done();
    if (gActorSlots.slot1Request != -1 && gSlotActorSaveRecord.activeRequestSecond == gActorSlots.slot1Request) {
        gSlotActorSaveRecord.activeRequestSecond = -1;
    }
    if (D_8002DBD4 != -1 && gSlotActorSaveRecord.activeRequestFirst == D_8002DBD4) {
        gSlotActorSaveRecord.activeRequestFirst = -1;
    }
    restore_default_camera_pointers();
    clear_object_type_subobject_fields();
    if (gScriptQueueState != 0) {
        free_texture_heap_slots_for_owner(gScriptQueueState);
        gScriptQueueState = 0;
    }
    sweep_texture_slots(1);
    if (is_music_playing_or_queued() == 0) {
        send_audio_sound_request(0x32, D_8007BF56, 1, 0x7F);
    }
    D_8007BF54 = -1;
    if (gCurrentActorIndex >= 0) {
        actorCallback = gScriptActorEntries[gCurrentActorIndex].callback;
        if (actorCallback != NULL) {
            actorCallback(gCurrentActorIndex);
            if (gScriptQueueState != 0 && (u32)(gGameMode - 4) < 2) {
                free_texture_heap_slots_for_owner(gScriptQueueState);
                gScriptQueueState = 0;
            }
        }
    }
    if (gAcquiredObjectTable.pendingIndex != 0x3F) {
        evict_model_cache_entry(gAcquiredObjectTable.pendingIndex);
        gAcquiredObjectTable.pendingIndex = 0x3F;
    }
    return 1;
}
