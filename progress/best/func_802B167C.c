#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); s32 func_80296738(s32); s32 func_802968C0(M2C_UNK, M2C_UNK); M2C_UNK func_802A5D00(void *, M2C_UNK *); f32 func_802A65D0(void *, f32, f32); extern s32 D_8002C7B4;
typedef struct { unsigned char pad_0[84]; int field_54; int field_58; int field_5C; } __repair_record_arg0;
void func_802B167C(void *arg0) {
 f32 zero=0.0f;
 f32 k_0p95; char sp10[0x18]; f32 sp28[7]; M2C_UNK sp44; s32 sp74[3]; s8 sp80; s32 sp90; f64 frame_pad[8]; s32 t;
 t=func_80296738(D_8002C7B4); sp90=t;
 k_0p95 = 0.95f;
 if(t) {
  *(s32 *)&sp28[3]=((__repair_record_arg0*)arg0)->field_54; *(s32 *)&sp28[4]=((__repair_record_arg0*)arg0)->field_58; *(s32 *)&sp28[5]=((__repair_record_arg0*)arg0)->field_5C;
  sp74[0]=func_802968C0(0x17,0);
  sp28[2]=zero; sp28[0]=zero; sp74[2]=0; sp74[1]=0; sp80=-1;
  sp28[1]=*(f32*)0x216964;
  sp28[6]=func_802A65D0(arg0,1.0f,k_0p95);
  func_802A5D00((s8*)arg0+0x6C,&sp44);
  func_8025DD7C(sp10,2,6,-1);
 }
}
