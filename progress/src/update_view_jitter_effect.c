extern char gEffectDelta[];
/* machine draft (m2c) */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits=(u32)(expr),*(f32*)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type,expr) ((type)(m2c_fbits=(expr),*(u32*)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
f32 random_offset(f32); s32 finish_expired_effect(void*); s32 update_effect(); s32 spawn_child_effect_with_fields(void*,s32*,f32,s32,s32,s32,s32);
extern s32 gParticleVelBase; extern void *gView; extern s32 gEffectFrameTimes;
typedef struct {f32 x,y,z;} Vec3f;
/**
 * Ticks one view-jitter effect actor. It runs the shared effect update for
 * the actor (the caller keeps the actor pointer in $a0), adds a random
 * jitter offset to each component of the gView vector, and spawns a child
 * effect at the actor's position (+0x54) whose first field scales in with
 * the elapsed fraction of the actor's timer (+0x30 of its initial value
 * at +0x2C); the child's second field is the +0x10 scale field divided by
 * the initial timer, sign-tagged below the ROM threshold constant.
 * Finally it counts the timer down by the frame delta at gEffectDelta,
 * clamps it at zero, and finishes the effect once it has expired.
 * The absolute ROM constants (0x216AB8 jitter, 0x216ABC threshold, and the
 * pointer at 0x217C14 holding the two scale fields) are kept as addresses,
 * matching sibling effects in this segment.
 */
void update_view_jitter_effect(void *effect) {
s32 *velocityBase; f32 newTimer,jitterAmount,fieldAt08,fieldAt10,fieldPerDuration,threshold,initialTimer; void *scaleFields; f32 timerRemaining;
do { update_effect(); } while (0);
scaleFields=(void*)0x210000;
jitterAmount=*(f32*)0x216AB8;
scaleFields=*(void* volatile*)((s8*)scaleFields+0x7c14);
fieldAt10=*(f32*)((s8*)scaleFields+0x10); fieldAt08=*(f32*)((s8*)scaleFields+8);

((Vec3f*)gView)->x += random_offset(jitterAmount);
((Vec3f*)gView)->y += random_offset(jitterAmount);
((Vec3f*)gView)->z += random_offset(jitterAmount);
timerRemaining=*(f32*)((s8*)effect+0x30);
initialTimer=*(f32*)((s8*)effect+0x2c);
threshold=*(f32*)0x216ABC;
fieldPerDuration=fieldAt10/initialTimer; velocityBase=&gParticleVelBase;
spawn_child_effect_with_fields((s8*)effect+0x54,velocityBase,fieldAt08-((timerRemaining/initialTimer)*fieldAt08),(!(threshold<=fieldPerDuration))?(s32)fieldPerDuration:(s32)((s32)(fieldPerDuration-threshold)|0x80000000),1,0x21,0);
newTimer=*(f32*)((s8*)effect+0x30)-*(f32*)((s8*)&gEffectDelta);
*(f32*)((s8*)effect+0x30)=newTimer;
if(newTimer<=0.0f) *(f32*)((s8*)effect+0x30)=0.0f;
if(*(f32*)((s8*)effect+0x30)<=0.0f) finish_expired_effect(effect);
}
