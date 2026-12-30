/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 func_8011B7E0(f32, f32);                      /* extern */
s32 vec3_normalize();
void *spawn_particle();
extern char D_80036C68[];

/**
 * Allocates a particle with spawn_particle(origin, NULL, D_80036C68); when one is available it stores
 * particleType at +0x6C, sizeB4 at +0x4C, sizeB0 at +0xC, flagByte at +0x72 (clearing +0x73), and the
 * variant as an unsigned-converted float at +0x58. sizeValue (bumped by the constant at 0x215FA0 when
 * equal to it) goes to +0x50/+0x54. The direction is normalized in place, and the position at +0x24 is
 * basePosition plus the two-argument angle helper func_8011B7E0 (the project's sqrtf symbol) applied
 * to the direction's horizontal components, scaled by the constant at 0x215FA4. Returns the particle,
 * or NULL when the pool is empty.
 */
void *spawn_directional_particle(s32 origin, void *direction, void *basePosition, s32 particleType, s32 variant, f32 sizeB4, f32 sizeValue, f32 sizeB0, s32 flagByte) {
    f32 thresholdConstant;
    f32 directionZ;
    f32 directionX;
    f32 angleScale;
    f32 adjustedSize;
    f64 variantAsDouble;
    void *particle;

    adjustedSize = sizeValue;
    particle = spawn_particle(origin, 0, D_80036C68);
    if (particle != NULL) {
        thresholdConstant = *(f32 *)0x215FA0;
        if (adjustedSize == thresholdConstant) {
            adjustedSize += thresholdConstant;
        }
        M2C_FIELD(particle, s32 *, 0x6C) = particleType;
        M2C_FIELD(particle, s8 *, 0x73) = 0;
        M2C_FIELD(particle, f32 *, 0x50) = adjustedSize;
        M2C_FIELD(particle, f32 *, 0x54) = adjustedSize;
        M2C_FIELD(particle, f32 *, 0x4C) = sizeB4;
        M2C_FIELD(particle, f32 *, 0xC) = sizeB0;
        vec3_normalize(direction);
        directionX = M2C_FIELD(direction, f32 *, 0);
        directionZ = M2C_FIELD(direction, f32 *, 8);
        angleScale = *(f32 *)0x215FA4;
        M2C_FIELD(particle, f32 *, 0x24) = (f32) ((func_8011B7E0(sqrtf((directionX * directionX) + (directionZ * directionZ)), directionX) * angleScale) + M2C_FIELD(basePosition, f32 *, 0));
        M2C_FIELD(particle, f32 *, 0x28) = (f32) ((func_8011B7E0(M2C_FIELD(direction, f32 *, 0), M2C_FIELD(direction, f32 *, 8)) * angleScale) + M2C_FIELD(basePosition, f32 *, 4));
        variantAsDouble = (f64) variant;
        M2C_FIELD(particle, f32 *, 0x2C) = (f32) M2C_FIELD(basePosition, f32 *, 8);
        if (variant < 0) {
            variantAsDouble += *(f64 *)0x215FA8;
        }
        M2C_FIELD(particle, f32 *, 0x58) = (f32) variantAsDouble;
        M2C_FIELD(particle, s8 *, 0x72) = (s8) flagByte;
    }
    return particle;
}
