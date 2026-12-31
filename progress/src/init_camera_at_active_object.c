typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0xC]; Vec3 vel; Vec3 rot; Vec3 pos; u8 pad30[0x38]; s32 unk68; u8 pad6C[5]; u8 activeModelId; } Camera;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Actor;
typedef struct { u8 pad0[8]; s16 cameraMotionFlag; u8 padA[0x2A]; } Level;
typedef struct { u8 pad0[0x10]; s32 entityPool; u8 pad14[8]; s16 entityPoolCount; } Music;
extern s32 gObjectList;
extern s32 gOverlayEffectAngle;
extern Camera gCamera;
extern Actor *gActiveObject;
extern Vec3 gMode0Camera;
extern s32 gActiveModelId;
extern const Level gLevels[];
extern s32 gLevelId;
extern Vec3 gMode1Camera;
extern s32 D_800305F8;
extern u8 gCameraMotion[];
extern Music *gCurrentLevel;
extern s32 D_800312C0;
extern s32 gEntityPool;
extern s32 gEntityPoolCount;
void wait_pi_dma_done(void);
void set_active_model(s32, s32, s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void reset_active_entities(void);
/**
 * Sets up the camera for the given object/model id: waits for DMA, activates
 * the model, snaps the camera (and the mode-0 camera) to the active object's
 * position with zero velocity and pitch/roll, starts the camera motion on
 * levels that use one, and resets the entity pool when the level defines one.
 */
void init_camera_at_active_object(s32 objectId) {
    wait_pi_dma_done();
    gOverlayEffectAngle = 1;
    set_active_model(gObjectList, objectId, 1);
    gCamera.activeModelId = objectId;
    gActiveModelId = objectId;
    gMode1Camera.x = gMode0Camera.x = gCamera.pos.x = gActiveObject->pos.x;
    gMode1Camera.y = gMode0Camera.y = gCamera.pos.y = gActiveObject->pos.y;
    gMode1Camera.z = gMode0Camera.z = gCamera.pos.z = gActiveObject->pos.z;
    D_800305F8 = 0;
    gCamera.rot.x = 0.0f;
    gCamera.rot.z = 0.0f;
    gCamera.vel.x = 0.0f;
    gCamera.vel.y = 0.0f;
    gCamera.vel.z = 0.0f;
    gCamera.unk68 = 0;
    if (gLevels[gLevelId].cameraMotionFlag == 1) {
        start_motion(&gCamera, gCameraMotion, 0, 10, 0, 2);
    }
    D_800312C0 = 100;
    if (gCurrentLevel->entityPool != 0) {
        gEntityPool = gCurrentLevel->entityPool;
        gEntityPoolCount = gCurrentLevel->entityPoolCount;
        reset_active_entities();
    }
}
