#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
void func_80107D8C(s32, s32, s32, s32);
void waitPiDmaDone(void);
void reset_active_entities(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802600D8(s32);
void call_effect_channel_handler(s32, s32);
void set_active_model(s32, s32, s32);
extern u8 gLevels[];
extern s32 gActiveModelId;
extern s32 D_800305F8;
extern s32 gOverlayEffectAngle;
extern void *gCurrentLevel;
extern u8 D_8005EA0F;
extern s32 gObjectList;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 gLevelId;
extern u8 gCameraMotion[];
extern u8 gCamera[];

void func_8025C2B0(void) {
    s32 temp_v1;
    u8 *p;
    u8 *e_1;
    u8 *e_2;

    waitPiDmaDone();
    func_80107D8C(0x28, -1, 1, 0x7F);
    temp_v1 = M2C_FIELD(gCurrentLevel, s32 *, 0x10);
    gOverlayEffectAngle = 1;
    if (temp_v1 != 0) {
        gEntityPool = temp_v1;
        gEntityPoolCount = M2C_FIELD(gCurrentLevel, s16 *, 0x1C);
        reset_active_entities(gCurrentLevel);
    }
    {
        s32 a0 = gObjectList;
        e_1 = gLevels;
        e_2 = e_1 + gLevelId * 0x34;
        set_active_model(a0, *(s32 *)(e_2 + 4), 1);
    }
    p = gCamera;
    p[0x71] = D_8005EA0F;
    *(f32 *)(p + 0x24) = M2C_FIELD(gCurrentLevel, f32 *, 0x24);
    *(f32 *)(p + 0x28) = M2C_FIELD(gCurrentLevel, f32 *, 0x28);
    *(f32 *)(p + 0x2C) = M2C_FIELD(gCurrentLevel, f32 *, 0x2C);
    *(f32 *)(p + 0x1C) = M2C_FIELD(gCurrentLevel, f32 *, 0x30);
    *(s32 *)(p + 0x68) = 0;
    call_effect_channel_handler(1, 0x2710);
    D_800305F8 = 0;
    func_802600D8(0);
    func_802600D8(1);
    start_motion(gCamera, gCameraMotion, -1, 0xA, 0, 0);
    start_motion(gCamera, gCameraMotion, -1, 0xA, 0, 1);
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x20) = 0;
    start_motion(gCamera, gCameraMotion, 0, 0xA, 0, 2);
    gActiveModelId = (s8) p[0x71];
}
