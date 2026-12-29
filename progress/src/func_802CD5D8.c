/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern char gActorSlots[];
extern int D_80075580;
s32 start_motion();
s32 update_water_impulse();
s32 pan_camera_with_stick(f32);
s32 update_underwater_camera_motions();
s32 func_802CD63C();
s32 start_motion(void *, char *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern char gActorSlots[];
extern char gCameraMotion[];
extern char gCamera[];

void func_802CD5D8(void) {
    void *temp_s0;
    void *temp_s1;
    f32 temp_f0;
    update_underwater_camera_motions();
    temp_s1 = gActorSlots;
    if (M2C_FIELD(temp_s1, s32 *, 8) != 0) {
        if (M2C_FIELD(temp_s1, s32 *, 0x18) != 0) {
            temp_f0 = *(f32 *)0x2187F0;
        } else {
            temp_f0 = *(f32 *)0x2187F4;
        }
    } else if (M2C_FIELD(temp_s1, s32 *, 0x18) != 0) {
        temp_f0 = *(f32 *)0x2187F4;
    } else {
        temp_f0 = *(f32 *)0x2187F8;
    }
    pan_camera_with_stick(temp_f0);
    temp_s0 = gCamera;
    M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
    update_water_impulse();
    if (gInputHeld & 1) {
        start_motion(temp_s0, gCameraMotion, 0x24, 0xA, 0x50, 2);
        return;
    } else if (gInputHeld & 2) {
        start_motion(gCamera, gCameraMotion, 0x25, 0xA, 0x50, 2);
        return;
    }
    if ((gInputHeld & 4)) {
        if ((gInputHeld & 0x20)) {
            start_motion(gCamera, gCameraMotion, 0x26, 0xA, 0x50, 2);
        }
    }
    if (gInputHeld & 0x800000) {
        start_motion(gCamera, gCameraMotion, 0x26, 0xA, 0x50, 2);
    }
    if ((gInputHeld & 8)) {
        if ((gInputHeld & 0x20)) {
            start_motion(gCamera, gCameraMotion, 0x27, 0xA, 0x50, 2);
        }
    }
    if (gInputHeld & 0x01000000) {
        start_motion(gCamera, gCameraMotion, 0x27, 0xA, 0x50, 2);
    }
    if (gInputPressed & 0x80) {
        start_motion(gCamera, gCameraMotion, 0x28, 0xA, 0, 2);
    }
}

