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

M2C_UNK transform_motion_point(M2C_UNK *, s32, void *, void *); /* extern */
void *spawn_particle(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
extern M2C_UNK gParticleVelBase;
extern M2C_UNK D_80036D60;
extern M2C_UNK gCameraMotion;

typedef struct { s32 w[3]; } __repair_words3;
/**
 * Spawn the shot camera-motion particle: allocate one from the velocity base with particle-type data
 * D_80036D60, store the given velocity at +0x18, the effect offset at +0xC and track id at +0x6C, set
 * duration/life (+0x50/+0x54) from the constant at 0x2160CC, then transform the offset by the
 * camera-motion slot into the particle position (+0). Returns the particle, or NULL if none was free.
 */
void *spawn_camera_motion_particle(void *velocity, void *effectOffset, s32 trackId) {
    f32 lifetime;
    void *particle;

    particle = spawn_particle(&gParticleVelBase, 0, &D_80036D60);
    if (particle != NULL) {
        lifetime = *(f32 *)0x2160CC;
        M2C_FIELD(particle, s32 *, 0x6C) = trackId;
        M2C_FIELD(particle, s8 *, 0x73) = 0;
        M2C_FIELD(particle, __repair_words3 *, 0xC) = *(__repair_words3 *) ((s8 *) effectOffset + 0x0);
        M2C_FIELD(particle, f32 *, 0x50) = lifetime;
        M2C_FIELD(particle, f32 *, 0x54) = lifetime;
        M2C_FIELD(particle, __repair_words3 *, 0x18) = *(__repair_words3 *) ((s8 *) velocity + 0x0);
        transform_motion_point(&gCameraMotion, M2C_FIELD(particle, s32 *, 0x6C), particle + 0xC, particle);
    }
    return particle;
}

