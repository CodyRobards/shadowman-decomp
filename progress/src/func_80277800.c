typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0xC]; Vec3 vel; Vec3 rot; Vec3 pos; u8 pad30[0x38]; s32 unk68; u8 pad6C[5]; u8 unk71; } Camera;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Actor;
typedef struct { u8 pad0[8]; s16 unk8; u8 padA[0x2A]; } Level;
typedef struct { u8 pad0[0x10]; s32 unk10; u8 pad14[8]; s16 unk1C; } Music;
extern s32 gObjectList;
extern s32 gOverlayEffectAngle;
extern Camera gCamera;
extern Actor *gActiveObject;
extern Vec3 gMode0Camera;
extern s32 gActiveModelId;
extern const Level gLevels[];
extern s32 gLevelId;
extern Vec3 D_80074F70;
extern s32 D_800305F8;
extern u8 gCameraMotion[];
extern Music *gCurrentLevel;
extern s32 D_800312C0;
extern s32 gEntityPool;
extern s32 gEntityPoolCount;
void waitPiDmaDone(void);
void set_active_model(s32, s32, s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void reset_active_entities(void);
void func_80277800(s32 arg0) {
    waitPiDmaDone();
    gOverlayEffectAngle = 1;
    set_active_model(gObjectList, arg0, 1);
    gCamera.unk71 = arg0;
    gActiveModelId = arg0;
    D_80074F70.x = gMode0Camera.x = gCamera.pos.x = gActiveObject->pos.x;
    D_80074F70.y = gMode0Camera.y = gCamera.pos.y = gActiveObject->pos.y;
    D_80074F70.z = gMode0Camera.z = gCamera.pos.z = gActiveObject->pos.z;
    D_800305F8 = 0;
    gCamera.rot.x = 0.0f;
    gCamera.rot.z = 0.0f;
    gCamera.vel.x = 0.0f;
    gCamera.vel.y = 0.0f;
    gCamera.vel.z = 0.0f;
    gCamera.unk68 = 0;
    if (gLevels[gLevelId].unk8 == 1) {
        start_motion(&gCamera, gCameraMotion, 0, 10, 0, 2);
    }
    D_800312C0 = 100;
    if (gCurrentLevel->unk10 != 0) {
        gEntityPool = gCurrentLevel->unk10;
        gEntityPoolCount = gCurrentLevel->unk1C;
        reset_active_entities();
    }
}
