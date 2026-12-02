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
extern unsigned char D_8007DC06;
s32 func_80221A50(u8 *, s32, s16, s32, s32, s32, f32, f32, s32);
s32 func_80221CE8(u8 *, s32, s16, s16, s32, s32, f32, f32);
f32 func_8022A308(void *, s16);
void func_8022A358(void *, s16, f32 *, f32 *);
extern char D_8002D180[];
#define M2C_UNALIGNED32(x) (*(s32 *)(x))
void func_8022A984(s32 arg0, void *arg1, s16 arg2) {
 s32 sp28; u8 sp2B; f32 sp30,sp34,temp_fs0,temp_fs0f,temp_fv0; volatile u32 force_frame[2]; u16 var_s0,var_s3; u8 *temp_s2; void *var_s1;
 var_s1=arg1;
 if(var_s1!=NULL) {
 func_8022A358((void*)arg0,arg2,&sp30,&sp34);
 temp_fs0f=func_8022A308((void*)arg0,arg2);
 var_s3=M2C_FIELD(var_s1,u16*,0x18); var_s0=M2C_FIELD(var_s1,u16*,0x1A);
 temp_fs0=*(f32*)0x201E44;
 do {
 temp_s2=*((M2C_FIELD(var_s1,s8*,0x1D)*4)+D_8002D180);
 do { sp28=M2C_UNALIGNED32((s8*)var_s1+0x20); } while (0);
 if(arg2!=0) { f32 temp; temp=(f32)sp2B*temp_fs0f; temp_fv0=temp; if(temp_fs0<=temp_fv0) sp2B=(s32)(temp_fv0-temp_fs0)|0x80000000; else sp2B=(u8)(s32)temp_fv0; }
 if(M2C_FIELD(var_s1,s32*,0x18)!=0) { var_s3=(u16)M2C_FIELD(var_s1,s32*,0x18); var_s0=M2C_FIELD(var_s1,u16*,0x1A); }
 if(M2C_FIELD(var_s1,u16*,0x1E)!=0) func_80221A50(temp_s2,*(s32*)((s8*)var_s1+((D_8007DC06 << 2))),(s16)var_s3,var_s0,(s32)M2C_FIELD(var_s1,u8*,0x1C),sp28,sp30,sp34,(s32)(s16)M2C_FIELD(var_s1,u16*,0x1E));
 else func_80221CE8(temp_s2,*(s32*)((s8*)var_s1+((D_8007DC06 << 2))),(s16)var_s3,(s16)var_s0,(s32)M2C_FIELD(var_s1,u8*,0x1C),sp28,sp30,sp34);
 var_s1=M2C_FIELD(var_s1,void**,0x24); var_s0+=*temp_s2&0x7F;
 } while(var_s1!=NULL);
 }
}
