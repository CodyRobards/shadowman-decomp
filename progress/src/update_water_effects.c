typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad0[4];
    f32 unk04;
    u8 pad08[8];
    f32 unk10;
    u8 pad14[0x10];
    Vec3f pos;
} WaterObject;

extern s32 gCameraEventFlags, gSplashDone, D_80044FB8;
extern f32 gWaterLevel;
extern s32 gWaterFxActive, gCameraInWater, D_80072BD0, D_80072C18;
extern f32 D_800754F0, gCameraPosY;
extern u8 gCameraMotion[];
extern u16 gCameraMotionMode;
extern WaterObject gCamera;
extern Vec3f gCameraPos;
extern s32 gUnderwater;

s32 playSound(s16, s32, s32);
u32 randomNext(void);
void transform_motion_point(void *, s32, void *, void *);
s32 func_802654E8(void);
void add_camera_shake(f32, void *, s32, s32);
void *func_80297AF4(s32);
void func_80297EB4(s32);
void spawn_effect_once(s32, s32);

void update_water_effects(void) {
    Vec3f origin;
    Vec3f hit;
    Vec3f pos;
    f32 depth;
    s32 r;

    if (gCameraInWater != 0) {
        if (D_80044FB8 == 0) {
            D_800754F0 = (gWaterLevel - gCameraPosY) + (*(const f32 *)0x20DF30);
        } else {
            D_800754F0 = (gWaterLevel - gCamera.unk04) + (*(const f32 *)0x20DF34);
        }
        origin.x = origin.y = origin.z = 0.0f;
        transform_motion_point(gCameraMotion, D_80072BD0, &origin, &hit);
        if (hit.y < gWaterLevel) {
            if (gSplashDone == 0) {
                if (gCamera.unk10 < (*(const f32 *)0x20DF38)) {
                    pos = gCamera.pos;
                    pos.y = gWaterLevel;
                    func_80297EB4((s32)&pos);
                    playSound(0x10F, (s32)&gCamera.pos, 0);
                }
                gSplashDone = 1;
            }
        } else {
            gSplashDone = 0;
        }
        transform_motion_point(gCameraMotion, D_80072C18, &origin, &hit);
        if (hit.y == 0.0f && hit.x == 0.0f && hit.z == 0.0f) {
            gUnderwater = 0;
        } else if (hit.y < gWaterLevel - (*(const f32 *)0x20DF3C)) {
            if (gUnderwater == 0 && gCamera.unk10 < (*(const f32 *)0x20DF40)) {
                playSound(0x142, (s32)&gCamera.pos, 0);
            }
            gUnderwater = 1;
        } else {
            if (gUnderwater != 0) {
                playSound(0xBE, (s32)&gCameraPos, 0);
            }
            gUnderwater = 0;
        }
        if (func_802654E8() == 1 && (s32)randomNext() % 20 >= 19 && gUnderwater == 0) {
            pos.x = gCamera.pos.x + (f32)((s32)randomNext() % 50 - 25);
            pos.y = gWaterLevel;
            pos.z = gCamera.pos.z + (f32)((s32)randomNext() % 50 - 25);
            func_80297AF4((s32)&pos);
        }
    } else {
        gSplashDone = 0;
        D_800754F0 = (*(const f32 *)0x20DF44);
        if (gUnderwater != 0) {
            playSound(0xBE, (s32)&gCameraPos, 0);
        }
        gUnderwater = 0;
    }
    if (gWaterFxActive != 0) {
        if (!(gCameraEventFlags & 4)) {
            if (!(gCameraMotionMode & 4)) {
                add_camera_shake((*(const f32 *)0x20DF48), &gCameraPos, 9, 0);
                playSound(0xC2, (s32)&gCameraPos, 0);
            }
        } else if (gCameraMotionMode & 0x100) {
            spawn_effect_once(4, 9);
            spawn_effect_once(4, 0xD);
            spawn_effect_once(4, 0xF);
            spawn_effect_once(4, 0x13);
        }
    }
}

