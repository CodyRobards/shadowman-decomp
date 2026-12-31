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

void play_sound(s32 soundId, void *position, s32 voiceMode);
void transform_motion_point(s32 motionObject, s32 transformIndex, void *inputPoint, void *outputPoint);
extern f32 gParticleVelBase[];
extern s32 gSavedMotionObject;

/**
 * Transforms the particle base-velocity vector (gParticleVelBase) through
 * motion transform 0 of the saved motion object, then plays sound -1 at
 * the resulting point with voice mode 0. Like
 * play_sound_at_transformed_zero_point, but using gParticleVelBase as
 * the input point instead of a zero point. Reached through a pointer/
 * table dispatch (no direct callers in the ROM).
 */
void play_sound_at_transformed_particle_velocity_base(void) {
    char soundPosition[0x10];

    transform_motion_point(gSavedMotionObject, 0, gParticleVelBase, soundPosition);
    play_sound(-1, soundPosition, 0);
}
