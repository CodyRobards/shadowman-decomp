#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern unsigned char D_8007DC06;
s32 func_801032F0(f32, s32 *, s16, s32);
s32 func_801186D0();
s16 func_80221788();
s32 func_80221CE8(u8 *, s32 *, s16, s16, s32, s32, f32, f32);
f32 func_802296C4();
f32 func_8022A308();
s32 func_8022A358();
extern char D_201E28[];
extern char D_201E30[];
extern u16 D_8002C110;
extern char D_8002D180[];
extern u8 D_8005E6C0;
extern char D_8007DB78[];
struct __rows_var_s2_4 { struct { s32 m0; } e[1]; };
void func_8022A3B4(s32 arg0, u16 arg1, u16 arg2, void *arg3, void *arg4, s32 arg5) {
    int arg4_flag;
 s32 sp20; u8 sp120; u8 sp121; u8 sp122; u8 sp123; f32 sp128; f32 sp12C; u16 sp136;
 s32 *var_a1; s32 *var_s0; f32 temp_fs0; f32 temp_fs0f; f32 temp_fv0; f32 temp_fv0_2; f32 var_fa0;
 s16 temp_a1; s16 var_a2_2; s32 temp_a3; s32 temp_v1_2; s32 var_a2; s32 var_a3;
 u16 temp_a0; u16 temp_v1; u16 temp_v1_3; u16 var_s1; u16 var_s4; u16 var_s5; u16 var_s7; u16 var_v0;
 u8 *temp_s3; void *temp_s0; void *var_s2;
 var_s7=arg1; var_s5=arg2; sp136=(u16)arg5; var_s2=arg3;
 func_8022A358(arg0,(s16)arg5,&sp128,&sp12C);
 temp_fs0f=func_8022A308(arg0,(s16)arg5);
 if(var_s2!=NULL){ temp_fs0=*(f32*)0x201E38; do {
 temp_a0=(*(u16*)((s8 *)var_s2 + 0x1E));
 temp_s3=*(((*(s16*)((s8 *)var_s2 + 0x20))*4)+D_8002D180);
 if(temp_a0&1){var_s1=(*(u16*)((s8 *)var_s2 + 0x18));var_s4=(*(u16*)((s8 *)var_s2 + 0x1A));}
 else {var_s1=var_s7;if(temp_a0&0x10){var_s1=(*(u16*)((s8 *)var_s2 + 0x18));var_s5=(*(u16*)((s8 *)var_s2 + 0x1A));var_s7=var_s1;}var_s4=var_s5;}
 sp120=M2C_UNALIGNED32((*(s32*)((s8 *)var_s2 + 0x22)));
 do { arg4_flag = var_s2!=arg4; } while (0);
 if(arg4_flag){sp123=0x5A;if((*(u16*)((s8 *)var_s2 + 0x1E))&0x80){sp120=(u8)(sp120>>1);sp122=(u8)(sp122>>1);sp121=(u8)(sp121>>1);}}
 if((sp136<<0x10)!=0){temp_fv0=(f32)sp123*temp_fs0f;if(temp_fs0<=temp_fv0){sp123=(s32)(temp_fv0-temp_fs0)|0x80000000;}else{sp123=(u8)(s32)temp_fv0;}}
 temp_s0=(*(void**)((s8 *)var_s2 + 0x28));
 if(temp_s0!=NULL){temp_v1=(*(u16*)((s8 *)temp_s0 + 8));var_fa0=func_802296C4(temp_s0);
 if(temp_v1&4){temp_fv0_2=(*(f32*)((s8 *)temp_s0 + 0x14));var_fa0 = var_fa0 - temp_fv0_2;
var_fa0 = var_fa0 * (*(f32*)0x201E3C/((*(f32*)((s8 *)temp_s0 + 0x10))-temp_fv0_2));}
 else if(temp_v1&8){temp_v1_2=(s32)var_fa0;var_fa0=0.0f;if(temp_v1_2&(s32)(*(f32*)((s8 *)temp_s0 + 0xC)))var_fa0=*(f32*)0x201E40;}
 temp_a3=(*(s32*)((s8 *)temp_s0 + 0x18));
 if(temp_a3!=0){if((*(u16*)((s8 *)temp_s0 + 8))&0x20){var_a2=(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0);var_a3=*(s32*)(((((s32)var_fa0*6)+D_8007DC06)*4)+temp_a3);var_a1=D_201E28;}
 else{var_a3=*(s32*)(((s32)var_fa0*4)+temp_a3);var_a2=(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0);var_a1=D_201E28;}}
 else {temp_a1=(*(s16*)((s8 *)temp_s0 + 0xA));if(temp_a1!=0){var_a1=D_201E28;var_a2=(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0);var_a3=func_801032F0(var_fa0,&sp20,temp_a1, var_a3);}
 else{
 s32 var_a3;var_a1=D_201E30;var_a2=(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0);var_a3=(s32)var_fa0;}}
 do { func_801186D0(&sp20,var_a1,var_a2); } while (0);var_s0=&sp20;}
 else var_s0=*(s32**)(var_s2+((D_8007DC06 << 2)));
 if(!((*(u16*)((s8 *)var_s2 + 0x1E))&0x100)||(D_8005E6C0!=0)){temp_v1_3=(*(u16*)((s8 *)var_s2 + 0x1C));
 if(temp_v1_3&4){if(!(temp_v1_3&1)){if(temp_v1_3&2)var_s1-=func_80221788(temp_s3,(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0));}
 else var_s1=(u16)((u32)(D_8002C110-func_80221788(temp_s3,(((struct __rows_var_s2_4 *)var_s2)->e[D_8007DC06].m0)))>>1);
 var_a2_2=(s16)var_s1;var_v0=(*(u16*)((s8 *)var_s2 + 0x1C))&0xFFFC;}
 else{var_v0=(*(u16*)((s8 *)var_s2 + 0x1C));var_a2_2=(s16)var_s1;}
 func_80221CE8(temp_s3,var_s0,var_a2_2,(s16)var_s4,(s32)var_v0,M2C_UNALIGNED32(sp120),sp128,sp12C);}
 var_s2=(*(void**)((s8 *)var_s2 + 0x34));var_s5+=*temp_s3&0x7F;
 }while(var_s2!=NULL);}
}
