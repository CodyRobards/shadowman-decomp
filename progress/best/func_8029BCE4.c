#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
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
extern float D_8007DB8C;
s32 func_8021E990(f32,f32,s32,u32,f32,f32,f32,f32,s32,s32,s32,s32,s32);
s32 func_80296738();
s32 func_80297174();
extern s32 D_8002C1B0;
extern char D_8007DB78[];
void func_8029BCE4(void *arg0) {
 u8 sp[8]; f32 temp_fv0,temp_fv0_2,temp_fv0_3,temp_fv0f,temp_fv0f_2;
 s32 *var_v0; s32 temp_a0,temp_v0,var_a0,key,var_v1_2; u32 var_a1; char *var_v1;
 M2C_FIELD(arg0,f32 *,0)+=M2C_FIELD(arg0,f32 *,0x18)*D_8007DB8C;
 M2C_FIELD(arg0,f32 *,4)+=M2C_FIELD(arg0,f32 *,0x1C)*D_8007DB8C;
 do { M2C_FIELD(arg0,f32 *,8)+=M2C_FIELD(arg0,f32 *,0x20)*D_8007DB8C; func_80297174(arg0,M2C_FIELD(arg0,s32 *,0x5C)); } while(0);
 if (!(M2C_FIELD(arg0,u8 *,0x72)&1)) M2C_FIELD(arg0,f32 *,0x1C)-=D_8007DB8C**(f32 *)0x215BC8;
 M2C_FIELD(arg0,f32 *,0x4C)=(M2C_FIELD(arg0,f32 *,0x54)/M2C_FIELD(arg0,f32 *,0x50))*M2C_FIELD(arg0,f32 *,0xC);
 temp_fv0=M2C_FIELD(arg0,f32 *,0x54)-D_8007DB8C; M2C_FIELD(arg0,f32 *,0x54)=temp_fv0;
 if(temp_fv0<=0) M2C_FIELD(arg0,f32 *,0x54)=0;
 temp_v0=func_80296738(M2C_FIELD(arg0,s32 *,0x6C)); D_8002C1B0=temp_v0;
 if(temp_v0) {
  temp_fv0_2=(M2C_FIELD(arg0,f32 *,0x54)/M2C_FIELD(arg0,f32 *,0x50))*M2C_FIELD(arg0,f32 *,0x10);
  temp_fv0f=*(f32 *)0x215BCC; var_a0=(u32)temp_fv0_2; key=var_a0; var_a1=0; var_v1=&sp[0];
  do { M2C_FIELD(var_v1,s8 *, var_a1 * 4 + 3)=(s8)key; M2C_FIELD(var_v1,s8 *, var_a1 * 4 + 2)=(s8)key; M2C_FIELD(var_v1,s8 *, var_a1 * 4 + 1)=(s8)key; M2C_FIELD(var_v1,u8 *, var_a1 * 4)=(u8)key;  var_a1++; } while(var_a1<4);
  temp_fv0_3=M2C_FIELD(arg0,f32 *,0x58); temp_fv0f_2=*(f32 *)0x215BD0;
  if(temp_fv0f_2<=temp_fv0_3) {var_v1_2=(s32)(temp_fv0_3-temp_fv0f_2)|0x80000000;var_v0=&D_8002C1B0;}
  else {var_v1_2=(s32)temp_fv0_3;var_v0=(s32 *)0x80030000;}
  temp_a0=*var_v0;
  if(temp_a0) do {func_8021E990(M2C_FIELD(arg0,f32 *,0),M2C_FIELD(arg0,f32 *,4),temp_a0,var_a1,M2C_FIELD(arg0,f32 *,8),M2C_FIELD(arg0,f32 *,0x4C),M2C_FIELD(arg0,f32 *,0x4C),*(f32 *)0x215BD4,(s32)*(u8 *)&sp[0],(s32)*(u8 *)&sp[1],(s32)*(u8 *)&sp[2],(s32)*(u8 *)&sp[3],temp_a0+(var_v1_2*0x10));} while(0);
 }
}
