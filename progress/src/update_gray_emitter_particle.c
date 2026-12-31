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
s32 random_next();
f32 random_scaled(f32);
M2C_UNK transform_motion_point(M2C_UNK *, s32, s32, void *);
M2C_UNK spawn_effect_particle_full(void *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern M2C_UNK gCameraMotion;
extern M2C_UNK gEffectFrameTimes;
/**
 * One step of a gray emitter particle: transforms the point at +0xC by the camera motion (indexed by
 * the id at +0x6C) into the particle position, spawns a gray (0x80,0x80,0x80) child effect with zero
 * x/z velocity, a random-scaled y velocity and lifetime, texture 0x1C and a random starting frame 0-2,
 * then ticks its life at +0x54 down by the frame delta, clamped at zero. The __repair_* locals, goto
 * loop and M2C_FIELD accesses are kept as matching requires.
 */
void update_gray_emitter_particle(void *particle) {
    f32 __repair_fzero = 0.0f;
    f32 spawnVelocity[3]; f32 childLife; f32 remainingLife;
    transform_motion_point(&gCameraMotion, M2C_FIELD(particle,s32 *,0x6C), particle+0xC,particle);
    spawnVelocity[2]=__repair_fzero; spawnVelocity[0]=__repair_fzero;
    spawnVelocity[1]=random_scaled(*(f32 *)0x2160D0)+*(f32 *)0x2160D4;
    childLife=random_scaled(*(f32 *)0x2160D8)+*(f32 *)0x2160DC;
    { f32 __unused = 0.0f; (void)__unused; }
    { f32 startingFrame = (f32)(random_next()%3); __repair_rows: { spawn_effect_particle_full(particle,spawnVelocity,0.999f,0.8f,childLife,0x1C,startingFrame,0x80,0x80,0x80,3); } }
    if(0) goto __repair_rows;
    remainingLife=M2C_FIELD(particle,f32 *,0x54)-M2C_FIELD(&gEffectFrameTimes,f32 *,4);
    M2C_FIELD(particle,f32 *,0x54)=remainingLife;
    if(remainingLife<=0.0f) M2C_FIELD(particle,f32 *,0x54)=__repair_fzero;
}
