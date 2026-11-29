#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
void func_8023F210(void *arg0) {
 f32 a,b,c,d,sum,k;
 a=M2C_FIELD(arg0,f32*,0); b=M2C_FIELD(arg0,f32*,4); c=M2C_FIELD(arg0,f32*,8); d=M2C_FIELD(arg0,f32*,0xc);
 sum=((a*a+b*b)+c*c)+d*d;
 if (sum > 0.0f) {
   k=*(f32*)0x202658/(f32)sqrt((f64)sum);
   M2C_FIELD(arg0,f32*,0)=a*k; M2C_FIELD(arg0,f32*,4)=b*k; M2C_FIELD(arg0,f32*,8)=c*k; M2C_FIELD(arg0,f32*,0xc)=d*k;
 } else {
   M2C_FIELD(arg0,f32*,4)=0.0f; M2C_FIELD(arg0,f32*,8)=0.0f; M2C_FIELD(arg0,f32*,0xc)=0.0f; M2C_FIELD(arg0,f32*,0)=*(f32*)0x20265c;
 }
}
