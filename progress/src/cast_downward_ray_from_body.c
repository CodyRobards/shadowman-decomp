/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK run_trace_sweep_with_mode(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern void *gBody;
extern M2C_UNK gAimOrigin;
extern M2C_UNK gAttackAimTarget;

/**
 * Sets the aim ray from the current actor body's position (gBody+0x24) to a point directly below it,
 * downwardOffset lower in Y, then runs the mode-3 trace sweep between them. Returns the trace result
 * in $f0 for callers checking the distance to the ground below.
 */
void cast_downward_ray_from_body(f32 downwardOffset) {
    M2C_FIELD(&gAimOrigin, f32 *, 0) = (f32) M2C_FIELD(gBody, f32 *, 0x24);
    M2C_FIELD(&gAimOrigin, f32 *, 4) = (f32) M2C_FIELD(gBody, f32 *, 0x28);
    M2C_FIELD(&gAimOrigin, f32 *, 8) = (f32) M2C_FIELD(gBody, f32 *, 0x2C);
    M2C_FIELD(&gAttackAimTarget, f32 *, 0) = (f32) M2C_FIELD(gBody, f32 *, 0x24);
    M2C_FIELD(&gAttackAimTarget, f32 *, 4) = (f32) (M2C_FIELD(gBody, f32 *, 0x28) - downwardOffset);
    M2C_FIELD(&gAttackAimTarget, f32 *, 8) = (f32) M2C_FIELD(gBody, f32 *, 0x2C);
    run_trace_sweep_with_mode(&gAimOrigin, &gAttackAimTarget, 0x3F800000, 3);
}

