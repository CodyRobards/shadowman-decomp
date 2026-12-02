/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-strength-reduce, tried by autopilot */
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
f32 func_802403D4(f32 *, f32 *, f32);
extern s32 D_80036944;
extern f32 D_8007558C;
typedef struct { f32 x, y, z; } F32x3;
s16 func_8010D28C(void *arg0, s32 arg1, s32 arg2) {
 f32 sp10[3]; f32 sp20[3]; f32 sp30[3];
 f32 temp_f0,temp_f20,temp_f23,temp_f2,temp_f3,temp_f4,temp_f6,var_f21;
 s16 *temp_s0; s32 temp_a1,var_s1,var_v0,var_s3;
 var_s3=-1U;
 *(F32x3 *)&sp10[0]=*(F32x3 *)((char *)arg0+0);
 var_s1=arg2;
 var_f21=*(f32 *)0x102008;
 sp10[1]+=*(f32 *)0x10200C;
 if ((arg2<<0x10)!=0) {
  temp_f23=*(f32 *)0x102010;
  do {
   temp_a1=var_s1-1;
   temp_s0 = (void *)(((s32)(temp_a1<<0x10)>>0xF)); temp_s0 = (void *)((char *)temp_s0 + (s32)(arg1));
   temp_f4=M2C_FIELD(((*temp_s0*0x34)+D_80036944),f32 *,4);
   sp30[0]=temp_f4;
   temp_f3=M2C_FIELD(((*temp_s0*0x34)+D_80036944),f32 *,8);
   var_s1=temp_a1; temp_a1=var_s1;
   sp30[1]=temp_f3;
   temp_f2=M2C_FIELD(((*temp_s0*0x34)+D_80036944),f32 *,0xC);
   sp30[2]=temp_f2;
   if (fabs((f64)(sp10[1]-temp_f3))<*(f64 *)0x102018) {
    temp_f6=sp10[0]-temp_f4; temp_f0=sp10[2]-temp_f2;
    temp_f20=(temp_f6*temp_f6)+(temp_f0*temp_f0);
    var_v0=var_s1<<0x10;
    if(temp_f20<var_f21) {
     sp20[0]=temp_f4; sp20[2]=temp_f2; sp20[1]=temp_f3+*(f32 *)0x102020;
     var_v0=var_s1<<0x10;
     if(func_802403D4(&D_8007558C,sp20,temp_f23)!=0.0f) {
      var_v0=var_s1<<0x10;
      if(func_802403D4(sp10,sp20,temp_f23)!=0.0f) {
       var_f21=temp_f20; var_s3=(u16)*temp_s0; goto block_7;
      }
     }
    }
   } else {
block_7: var_v0=var_s1<<0x10;
   }
  } while(var_v0!=0);
 }
 return (s16)var_s3;
}
