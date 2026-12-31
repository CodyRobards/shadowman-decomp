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

f32 sqrtf(f32, f32);                        /* extern */
extern s32 D_80045C40;
extern M2C_UNK gCamera;

/**
 * Camera script-step handler for a 16-byte step holding a point at +4 (x at +4, z at +0xC): sets the
 * camera yaw field at gCamera+0x1C to the two-argument sqrtf (atan2) helper of the step-vs-camera X/Z
 * offsets, scaled by the float constant at 0x21ACAC, sets camera state flag D_80045C40 to 1, and
 * returns the next step (step+0x10). Called through a table.
 */
void *set_camera_yaw_toward_step_point(void *step) {
    M2C_UNK *camera;
    f32 yaw;
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];

    camera = &gCamera;
    yaw = sqrtf(M2C_FIELD(step, f32 *, 4) - M2C_FIELD(camera, f32 *, 0x24), M2C_FIELD(step, f32 *, 0xC) - M2C_FIELD(camera, f32 *, 0x2C)) * *(f32 *)0x21ACAC;
    D_80045C40 = 1;
    M2C_FIELD(camera, f32 *, 0x1C) = yaw;
    return step + 0x10;
}

