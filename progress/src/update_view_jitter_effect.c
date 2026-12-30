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
f32 randomOffset(f32); s32 finish_expired_effect(void*); s32 update_effect(); s32 spawn_child_effect_with_fields(void*,s32*,f32,s32,s32,s32,s32);
extern s32 gParticleVelBase; extern void *gView; extern s32 gEffectFrameTimes;
typedef struct {f32 x,y,z;} R;
void update_view_jitter_effect(void *arg0) {
s32 *base; f32 temp_f0,temp_f20,temp_f21,temp_f22,temp_f22_2,temp_f2,temp_f5; void *temp_v0; f32 temp;
do { update_effect(); } while (0);
temp_v0=(void*)0x210000;
temp_f20=*(f32*)0x216AB8;
temp_v0=*(void* volatile*)((s8*)temp_v0+0x7c14);
temp_f22=*(f32*)((s8*)temp_v0+0x10); temp_f21=*(f32*)((s8*)temp_v0+8);

((R*)gView)->x += randomOffset(temp_f20);
((R*)gView)->y += randomOffset(temp_f20);
((R*)gView)->z += randomOffset(temp_f20);
temp=*(f32*)((s8*)arg0+0x30);
temp_f5=*(f32*)((s8*)arg0+0x2c);
temp_f2=*(f32*)0x216ABC;
temp_f22_2=temp_f22/temp_f5; base=&gParticleVelBase;
spawn_child_effect_with_fields((s8*)arg0+0x54,base,temp_f21-((temp/temp_f5)*temp_f21),(!(temp_f2<=temp_f22_2))?(s32)temp_f22_2:(s32)((s32)(temp_f22_2-temp_f2)|0x80000000),1,0x21,0);
temp_f0=*(f32*)((s8*)arg0+0x30)-*(f32*)((s8*)&gEffectDelta);
*(f32*)((s8*)arg0+0x30)=temp_f0;
if(temp_f0<=0.0f) *(f32*)((s8*)arg0+0x30)=0.0f;
if(*(f32*)((s8*)arg0+0x30)<=0.0f) finish_expired_effect(arg0);
}
