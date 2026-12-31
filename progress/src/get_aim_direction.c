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

s32 normalize_vec();
extern char gAimTargets[];

/**
 * If aim target slot targetIndex is set, writes the normalized direction from fromPos to that target's
 * position into outDir. Callers scale outDir to aim an effect or shot from the camera/origin toward
 * the locked target.
 */
void get_aim_direction(s32 targetIndex, void *outDir, void *fromPos) {
    char *__base_D_8007BDE8;
    void **temp_a0;
    void *temp_v0;

    __base_D_8007BDE8 = gAimTargets;
    temp_a0 = (targetIndex * 4) + __base_D_8007BDE8;
    temp_v0 = *temp_a0;
    if (temp_v0 != NULL) {
        M2C_FIELD(outDir, f32 *, 0) = (f32) (M2C_FIELD(temp_v0, f32 *, 0) - M2C_FIELD(fromPos, f32 *, 0));
        M2C_FIELD(outDir, f32 *, 4) = (f32) (M2C_FIELD(*temp_a0, f32 *, 4) - M2C_FIELD(fromPos, f32 *, 4));
        M2C_FIELD(outDir, f32 *, 8) = (f32) (M2C_FIELD(*temp_a0, f32 *, 8) - M2C_FIELD(fromPos, f32 *, 8));
        normalize_vec(outDir);
    }
}

