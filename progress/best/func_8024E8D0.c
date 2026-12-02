/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
M2C_UNK func_80109318(M2C_UNK, f32 *, M2C_UNK);
s16 func_80231A5C(void *);
M2C_UNK func_8023A0DC(f32, f32, f32, f32 *, void *);
M2C_UNK func_8026E26C(M2C_UNK);
s32 func_8026E2F4(M2C_UNK);
M2C_UNK func_8026E4CC(void *, s16);
extern s32 D_80074BB0;
#define sp18 (*(f32 *)(sp + 0x0))
#define sp1C (*(f32 *)(sp + 0x4))
#define sp20 (*(f32 *)(sp + 0x8))
#define sp28 (*(f32 *)(sp + 0x10))
#define sp2C (*(f32 *)(sp + 0x14))
#define sp30 (*(f32 *)(sp + 0x18))
void func_8024E8D0(void *arg0) {
    s32 temp_copy;
 u8 sp[32]; s16 temp_s1; s32 temp_v0_2,temp_v1,temp_v1_2,var_v0; f32 temp_ft; u16 temp_v0; void *temp_s0,*temp_s2;
 temp_s0=M2C_FIELD(arg0,void **,8); M2C_FIELD(temp_s0,s16 *,0x78)=1; temp_s2=M2C_FIELD(temp_s0,void **,0x6C); M2C_FIELD(temp_s0,u16 *,0x7E)=(u16)(M2C_FIELD(temp_s0,u16 *,0x7E)&0xFFFE);
 if((M2C_FIELD(temp_s2,s32 *,0)==0)&&(D_80074BB0==4)&&(func_8026E2F4(0x44)!=0)){ { long long phantom_wide = temp_copy; }func_8026E4CC(temp_s0,M2C_FIELD(temp_s0,s16 *,0x7A));temp_v1=(s32)M2C_FIELD(M2C_FIELD(temp_s0,void **,0x64),u16 *,0x12)*2;func_8023A0DC(0,0,(f32)temp_v1,&sp18,temp_s0+0x34);M2C_FIELD(temp_s0,f32 *,0x24)=(f32)(M2C_FIELD(temp_s0,f32 *,0x24)+sp18);M2C_FIELD(temp_s0,f32 *,0x28)=(f32)(M2C_FIELD(temp_s0,f32 *,0x28)+sp1C);M2C_FIELD(temp_s0,f32 *,0x2C)=(f32)(M2C_FIELD(temp_s0,f32 *,0x2C)+sp20);M2C_FIELD(temp_s2,s32 *,0)=2;}
 temp_s1=M2C_FIELD(temp_s0,s16 *,0x7A);
 switch(temp_s1){case 1: temp_v1=M2C_FIELD(temp_s2,s32 *,0);if(temp_v1!=temp_s1){switch(temp_v1){case 2:M2C_FIELD(temp_s0,s16 *,0x7A)=(s16)temp_v1;break;case 0:func_8026E4CC(temp_s0,1);temp_v0=M2C_FIELD(M2C_FIELD(temp_s0,void **,0x64),u16 *,0x12);temp_v1_2=(s32)temp_v0*2;var_v0=temp_v1_2;if(temp_v1_2<0)var_v0=temp_v1_2+0xF;M2C_FIELD(temp_s2,s32 *,8)=0;M2C_FIELD(temp_s2,s32 *,4)=(s32)(var_v0>>4);M2C_FIELD(sp,s32 *,0x10)=M2C_FIELD(temp_s0,s32 *,0x24);temp_copy = M2C_FIELD(temp_s0,s32 *,0x2C);
 M2C_FIELD(sp,s32 *,0x14)=M2C_FIELD(temp_s0,s32 *,0x28);M2C_FIELD(temp_s2,s32 *,0)=(s32)temp_s1;M2C_FIELD(sp,s32 *,0x18) = temp_copy;func_8023A0DC(0,0,(f32)temp_v1_2**(f32 *)0x2030B8,&sp18,temp_s0+0x34);sp28+=sp18;sp2C+=sp1C;sp30+=sp20;func_80109318(0x132,&sp28,0);break;}}else{func_8023A0DC(0,0,(f32)M2C_FIELD(temp_s2,s32 *,4),&sp18,temp_s0+0x34);M2C_FIELD(temp_s0,f32 *,0x24)=(f32)(M2C_FIELD(temp_s0,f32 *,0x24)+sp18);M2C_FIELD(temp_s0,f32 *,0x28)=(f32)(M2C_FIELD(temp_s0,f32 *,0x28)+sp1C);M2C_FIELD(temp_s0,f32 *,0x2C)=(f32)(M2C_FIELD(temp_s0,f32 *,0x2C)+sp20);temp_v0_2=M2C_FIELD(temp_s2,s32 *,8)+1;M2C_FIELD(temp_s2,s32 *,8)=temp_v0_2;if(temp_v0_2>=0x10){M2C_FIELD(temp_s2,s32 *,0)=2;if(D_80074BB0==4)func_8026E26C(0x44);}}case 2:M2C_FIELD(temp_s0,s16 *,0x78)=func_80231A5C(temp_s0);M2C_FIELD(temp_s0,u16 *,0x7E)=(u16)(M2C_FIELD(temp_s0,u16 *,0x7E)|1);break;}
 M2C_FIELD(temp_s0,f32 *,0x58)=(f32)M2C_FIELD(temp_s0,f32 *,0x24);M2C_FIELD(temp_s0,f32 *,0x5C)=(f32)M2C_FIELD(temp_s0,f32 *,0x28);M2C_FIELD(temp_s0,f32 *,0x60)=(f32)M2C_FIELD(temp_s0,f32 *,0x2C);
}
