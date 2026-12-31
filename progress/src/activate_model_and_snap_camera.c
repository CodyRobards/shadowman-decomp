typedef struct { f32 x, y, z; } Vec3_3C8;
typedef struct { Vec3_3C8 pos; u8 pad[0x41]; s8 unk4D; } S_3C8;
typedef struct { u8 pad[0x10]; s32 unk10; u8 pad14[8]; s16 unk1C; } G_3C8;
typedef struct { u8 pad[0x16]; s16 unk16; } H_3C8;
typedef struct { void *unk0; } E_3C8;
extern S_3C8 gCameraPos;
extern Vec3_3C8 gPrevCameraPos;
extern s32 gActiveModelId;
extern E_3C8 **gObjectListHeads;
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern s32 gCameraTargetActorId;
extern s32 gCameraTargetFound;
extern Vec3_3C8 gCameraTargetOffset;
extern G_3C8 *gCurrentLevel;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 D_80074BFC;
extern H_3C8 *D_80075510;
extern f32 gAimConeHalfAngle;
extern u8 D_2C1034[];
void play_sound(s32, void *, s32);
void reset_active_entities(void *);
void invoke_callback_on_flagged_objects(void *, s32, void *);
void set_active_model(s32, s32, s32);

/**
 * Switch to a new active model and snap the camera to cameraPos: set_active_model + refresh globals,
 * play sound 0x1FB at the camera, 5 snap frames, camera/previous positions = cameraPos, camera model
 * byte = modelId; if the level defines an entity pool, install it and reset active entities; then
 * reset the aim helper vector/globals and walk the sound-group object list.
 */
void activate_model_and_snap_camera(Vec3_3C8 *cameraPos, s32 modelId)
{
    set_active_model(gObjectList, modelId, 1);
    gActiveModelId = modelId;
    play_sound(0x1FB, &gCameraPos, 0);
    gCameraSnapFrames = 5;
    D_80075510->unk16 = 2;
    gCameraPos.pos = *cameraPos;
    gPrevCameraPos = *cameraPos;
    gCameraPos.unk4D = modelId;
    gCameraSlotCounter = gSavedCameraSlotCounter;
    if (gCurrentLevel->unk10 != 0) {
        gEntityPool = gCurrentLevel->unk10;
        gEntityPoolCount = gCurrentLevel->unk1C;
        reset_active_entities(gCurrentLevel);
    }
    D_80074BFC = 1;
    gCameraTargetFound = 0;
    gCameraTargetOffset.x = 0.0f;
    gCameraTargetOffset.y = *(f32 *)0x218138;
    gCameraTargetOffset.z = *(f32 *)0x21813C;
    gCameraTargetActorId = 0x1F7;
    gAimConeHalfAngle = *(f32 *)0x218140;
    invoke_callback_on_flagged_objects(gObjectListHeads[gSoundGroupIndex]->unk0, 2, D_2C1034);
    gCameraSlotCounter = gSavedCameraSlotCounter;
}

