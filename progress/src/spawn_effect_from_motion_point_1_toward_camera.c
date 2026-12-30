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
s32 randomNext();
s32 transformVector(f32,f32,f32,s32*,void*);
s32 transform_motion_point();
f32 clamp_f32_symmetric(f32);
s32 spawn_effect_at();
extern char D_2178AC[]; extern void *gBody; extern char gCamera[]; extern s32 D_8007AF84; extern void *gActor;
void spawn_effect_from_motion_point_1_toward_camera(void) {
 char sp18[0x10]; s32 sp28[3]; f32 sp38[3];
 f32 temp_fa0,temp_fa0_2,temp_fs0,temp_fs0_2,temp_fv1;
 s32 temp_v1; s16 divisor; f32 *hero;
  f32 temp;
 sp28[0]=0; sp28[1]=0; sp28[2]=0;
 transform_motion_point(D_8007AF84,1,sp28,sp18);
 temp_fa0=*(f32*)0x21485C;
 transformVector(temp_fa0,temp_fa0,6.0f,sp28,gBody+0x34);
 divisor=60;
 temp_fs0=(f32)((s32)(randomNext()%divisor)+1);
 temp_v1=(s32)(randomNext()%divisor);
 temp_fv1=*(f32*)0x214860;
 temp_fs0_2=temp_fs0-temp_fv1;
 hero=(f32*)&gCamera;
 sp38[0]=(hero[9]-(*(f32*)((s8 *)gBody + 0x24)))+temp_fs0_2;
 temp = (f32)(temp_v1+1)-temp_fv1;
 temp_fa0_2=((hero[10]-(*(f32*)((s8 *)gBody + 0x28)))-*(f32*)0x214864)+temp;
 sp38[1]=temp_fa0_2;
 sp38[2]=(hero[11]-(*(f32*)((s8 *)gBody + 0x2C)))-temp_fs0_2;
 sp38[1]=clamp_f32_symmetric(temp_fa0_2);
 spawn_effect_at(sp18,sp38,D_2178AC,0,1,(s32)(*(u8*)((s8 *)gActor + 0x40)));
}
