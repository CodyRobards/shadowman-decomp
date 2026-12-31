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

M2C_UNK start_screen_fade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK build_euler_matrix(M2C_UNK *, M2C_UNK *);        /* extern */
void *spawn_particle(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK spawn_oriented_particle(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *, f32); /* extern */
extern M2C_UNK gParticleVelBase;
extern M2C_UNK D_80036BB8;
extern M2C_UNK D_80036BC4;
extern M2C_UNK D_80036D00;
extern M2C_UNK gCamera;

/**
 * Spawns an oriented particle and a second particle at the camera (both with the zero base velocity
 * vector), then, if the second spawn succeeded, starts a white screen fade (mode 1, duration 0x46) and
 * sets that particle's state to 0 and its duration/life to a constant. Called by script command 7 in
 * execute_script_command. The Euler matrix built at the start is not passed on (as in
 * spawn_burst_on_effect_contact).
 */
void spawn_camera_particles_and_screen_fade(void) {
    char orientationMatrix[0x30];
    f32 particleLifetime;
    void *particle;

    build_euler_matrix(&gParticleVelBase, orientationMatrix);
    spawn_oriented_particle(&gCamera, &gParticleVelBase, &gParticleVelBase, &D_80036BB8, &gParticleVelBase, &D_80036BC4, *(f32 *)0x216150);
    particle = spawn_particle(&gCamera, 0, &D_80036D00);
    if (particle != NULL) {
        start_screen_fade(1, 0x46, 0xFF, 0xFF, 0xFF);
        particleLifetime = *(f32 *)0x216154;
        M2C_FIELD(particle, s8 *, 0x73) = 0;
        M2C_FIELD(particle, f32 *, 0x54) = particleLifetime;
        M2C_FIELD(particle, f32 *, 0x50) = particleLifetime;
    }
}

