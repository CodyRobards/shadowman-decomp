typedef struct { s32 x, y, z; } Vec96F90;
extern Vec96F90 gParticleVelBase;
f32 func_8011B7E0(f32, f32);
s32 get_model_frame_count();
extern char gSweepState[];
f32 sqrtf(f32);

void reset_particle_on_impact(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    s8 *base;
    void *temp_s0;

    base = gSweepState;
    temp_s0 = (void *)(*(s32 *)(*(s8 **)(base + 0x8C) + 0x1C) + (*(u16 *)(*(s8 **)(base + 0x90) + 8) * 0x10));
    temp_fa0 = *(f32 *)((s8 *)temp_s0 + 0);
    temp_fv0 = *(f32 *)((s8 *)temp_s0 + 8);
    *(f32 *)((s8 *)arg0 + 0x24) = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0 * temp_fv0)), -*(f32 *)((s8 *)temp_s0 + 4));
    *(f32 *)((s8 *)arg0 + 0x28) = func_8011B7E0(-*(f32 *)((s8 *)temp_s0 + 0), -*(f32 *)((s8 *)temp_s0 + 8));
    *(s32 *)((s8 *)arg0 + 0x2C) = 0;
    *(Vec96F90 *)((s8 *)arg0 + 0x18) = gParticleVelBase;
    temp_fv0_2 = (f32)(get_model_frame_count(0) - 2);
    *(f32 *)((s8 *)arg0 + 0x50) = temp_fv0_2;
    *(f32 *)((s8 *)arg0 + 0x54) = temp_fv0_2;
    *(f32 *)((s8 *)arg0 + 0x58) = *(f32 *)0x2158F4;
    *(s8 *)((s8 *)arg0 + 0x73) = 1;
}


