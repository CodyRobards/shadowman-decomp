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

extern f32 gFrameDelta;

/**
 * Steps a pulsing pool-light entry's intensity (+0x18) by gFrameDelta each frame as a triangle wave:
 * while the direction flag (+0x40) is 0 it rises at the +0x3C rate and flips to 1 (clamped) at the
 * +0x48 maximum; while the flag is 1 it falls at the +0x38 rate and flips back to 0 (clamped) at the
 * +0x4C minimum. Called by apply_pulsing_pool_light before the light is applied to its vertices.
 */
void update_pulsing_pool_light_intensity(void *entry) {
    f32 risingIntensity;
    f32 fallingIntensity;
    f32 maxIntensity;
    f32 minIntensity;

    if (M2C_FIELD(entry, s16 *, 0x40) == 0) {
        risingIntensity = M2C_FIELD(entry, f32 *, 0x18) + (M2C_FIELD(entry, f32 *, 0x3C) * gFrameDelta);
        maxIntensity = M2C_FIELD(entry, f32 *, 0x48);
        M2C_FIELD(entry, f32 *, 0x18) = risingIntensity;
        if (maxIntensity < risingIntensity) {
            M2C_FIELD(entry, f32 *, 0x18) = maxIntensity;
            M2C_FIELD(entry, s16 *, 0x40) = 1;
        }
    } else {
        fallingIntensity = M2C_FIELD(entry, f32 *, 0x18) - (M2C_FIELD(entry, f32 *, 0x38) * gFrameDelta);
        minIntensity = M2C_FIELD(entry, f32 *, 0x4C);
        M2C_FIELD(entry, f32 *, 0x18) = fallingIntensity;
        if (fallingIntensity < minIntensity) {
            M2C_FIELD(entry, f32 *, 0x18) = minIntensity;
            M2C_FIELD(entry, s16 *, 0x40) = 0;
        }
    }
}

