typedef struct { s32 x, y, z; } ParticleVelocity;
extern ParticleVelocity gParticleVelBase;
f32 func_8011B7E0(f32, f32);
s32 get_model_frame_count();
extern char gSweepState[];
f32 sqrtf(f32);

/**
 * Re-initialises a falling particle after it bounces off a face (called from
 * sweep_effect_particle): derives pitch/yaw from the hit face's direction
 * record (selected by gSweepState's model/face pointers), resets velocity to
 * gParticleVelBase, sets duration/life to the model's frame count minus 2,
 * frame to the pooled constant, and state (+0x73) to 1 (active).
 *
 * Note: the ROM symbol sqrtf is really the two-argument atan2(y, x) (see
 * sqrtf's own source); func_8011B7E0 is the same routine. The inner sqrtf()
 * call's argument is the horizontal length sqrt(dirX^2 + dirZ^2), computed
 * by the sqrt.s in its delay slot, so pitch = atan2(length, -dirY) and
 * yaw = atan2(-dirX, -dirZ). These spellings are kept so the calls link to
 * the same symbol.
 */
void reset_particle_on_impact(void *particle) {
    f32 dirX;
    f32 dirZ;
    f32 lifeSpan;
    s8 *sweepState;
    void *directionRecord;

    sweepState = gSweepState;
    directionRecord = (void *)(*(s32 *)(*(s8 **)(sweepState + 0x8C) + 0x1C) + (*(u16 *)(*(s8 **)(sweepState + 0x90) + 8) * 0x10));
    dirX = *(f32 *)((s8 *)directionRecord + 0);
    dirZ = *(f32 *)((s8 *)directionRecord + 8);
    *(f32 *)((s8 *)particle + 0x24) = func_8011B7E0(sqrtf((dirX * dirX) + (dirZ * dirZ)), -*(f32 *)((s8 *)directionRecord + 4));
    *(f32 *)((s8 *)particle + 0x28) = func_8011B7E0(-*(f32 *)((s8 *)directionRecord + 0), -*(f32 *)((s8 *)directionRecord + 8));
    *(s32 *)((s8 *)particle + 0x2C) = 0;
    *(ParticleVelocity *)((s8 *)particle + 0x18) = gParticleVelBase;
    lifeSpan = (f32)(get_model_frame_count(0) - 2);
    *(f32 *)((s8 *)particle + 0x50) = lifeSpan;
    *(f32 *)((s8 *)particle + 0x54) = lifeSpan;
    *(f32 *)((s8 *)particle + 0x58) = *(f32 *)0x2158F4;
    *(s8 *)((s8 *)particle + 0x73) = 1;
}
