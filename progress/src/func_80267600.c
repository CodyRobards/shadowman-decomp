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

extern s32 gCameraEventFlags, D_80030ED8, D_80044FB8;
extern f32 D_8005E6E8;
extern s32 D_8005E9D8, D_8005E9F4, D_80072BD0, D_80072C18;
extern f32 D_800754F0, D_80075590;
extern u8 gCameraMotion[];
extern u16 gCameraMotionMode;
extern WaterObject gCamera;
extern Vec3f gCameraPos;
extern s32 D_800755F8;

s32 playSound(s16, s32, s32);
u32 randomNext(void);
void transform_motion_point(void *, s32, void *, void *);
s32 func_802654E8(void);
void add_camera_shake(f32, void *, s32, s32);
void *func_80297AF4(s32);
void func_80297EB4(s32);
void spawn_effect_once(s32, s32);

void func_80267600(void) {
    Vec3f origin;
    Vec3f hit;
    Vec3f pos;
    f32 depth;
    s32 r;

    if (D_8005E9F4 != 0) {
        if (D_80044FB8 == 0) {
            D_800754F0 = (D_8005E6E8 - D_80075590) + (*(const f32 *)0x20DF30);
        } else {
            D_800754F0 = (D_8005E6E8 - gCamera.unk04) + (*(const f32 *)0x20DF34);
        }
        origin.x = origin.y = origin.z = 0.0f;
        transform_motion_point(gCameraMotion, D_80072BD0, &origin, &hit);
        if (hit.y < D_8005E6E8) {
            if (D_80030ED8 == 0) {
                if (gCamera.unk10 < (*(const f32 *)0x20DF38)) {
                    pos = gCamera.pos;
                    pos.y = D_8005E6E8;
                    func_80297EB4((s32)&pos);
                    playSound(0x10F, (s32)&gCamera.pos, 0);
                }
                D_80030ED8 = 1;
            }
        } else {
            D_80030ED8 = 0;
        }
        transform_motion_point(gCameraMotion, D_80072C18, &origin, &hit);
        if (hit.y == 0.0f && hit.x == 0.0f && hit.z == 0.0f) {
            D_800755F8 = 0;
        } else if (hit.y < D_8005E6E8 - (*(const f32 *)0x20DF3C)) {
            if (D_800755F8 == 0 && gCamera.unk10 < (*(const f32 *)0x20DF40)) {
                playSound(0x142, (s32)&gCamera.pos, 0);
            }
            D_800755F8 = 1;
        } else {
            if (D_800755F8 != 0) {
                playSound(0xBE, (s32)&gCameraPos, 0);
            }
            D_800755F8 = 0;
        }
        if (func_802654E8() == 1 && (s32)randomNext() % 20 >= 19 && D_800755F8 == 0) {
            pos.x = gCamera.pos.x + (f32)((s32)randomNext() % 50 - 25);
            pos.y = D_8005E6E8;
            pos.z = gCamera.pos.z + (f32)((s32)randomNext() % 50 - 25);
            func_80297AF4((s32)&pos);
        }
    } else {
        D_80030ED8 = 0;
        D_800754F0 = (*(const f32 *)0x20DF44);
        if (D_800755F8 != 0) {
            playSound(0xBE, (s32)&gCameraPos, 0);
        }
        D_800755F8 = 0;
    }
    if (D_8005E9D8 != 0) {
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

