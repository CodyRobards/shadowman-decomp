#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
f32 func_8022EBE8(); s32 func_8029DAA0();
extern void *D_8007BB24;
typedef struct {
    char pad0[0x4];
    f32 m4;
} Rec_func_8029DA00_D_8007BB24;

void func_8029DA00(s32 arg0,f32 arg1){
    f32 __repair_pin_0;
f32 temp_fs0,temp_fs0f,temp_fv0,temp_fv0_2,temp_fv0f,var_fv0,var_fv0_2; s32 var_a0,var_s1; void *var_s0;
var_a0=arg0; var_s1=0;
if(arg1!=(((Rec_func_8029DA00_D_8007BB24 *) D_8007BB24)->m4)){
temp_fs0f=arg1**(f32*)0x215CF4; var_s0=D_8007BB24+0x2FC; (((Rec_func_8029DA00_D_8007BB24 *) D_8007BB24)->m4)=arg1; temp_fs0=temp_fs0f**(f32*)0x215CF8;
loop_2:
M2C_FIELD(var_s0,f32*,-0xC)=func_8022EBE8(temp_fs0f,M2C_BITWISE(f32,var_a0));
M2C_FIELD(var_s0,f32*,-8)=func_8022EBE8(temp_fs0f);
temp_fv0f=M2C_FIELD(var_s0,f32*,-0xC); M2C_FIELD(var_s0,f32*,-4)=func_8022EBE8(temp_fs0f);
if(temp_fv0f<(__repair_pin_0 = 0.0f)){func_8029DAA0();return;}
M2C_FIELD(var_s0,f32*,-0xC)=temp_fv0f+temp_fs0;
temp_fv0=M2C_FIELD(var_s0,f32*,-8);
if(!(temp_fv0<(__repair_pin_0 = 0.0f))) var_fv0=temp_fv0+temp_fs0; else var_fv0=temp_fv0-temp_fs0;
M2C_FIELD(var_s0,f32*,-8)=var_fv0;
temp_fv0_2=M2C_FIELD(var_s0,f32*,-4);
if(!(temp_fv0_2<(__repair_pin_0 = 0.0f))) var_fv0_2=temp_fv0_2+temp_fs0; else var_fv0_2=temp_fv0_2-temp_fs0;
M2C_FIELD(var_s0,f32*,-4)=var_fv0_2;
var_a0=M2C_BITWISE(s32,M2C_FIELD(var_s0,f32*,-8));
M2C_FIELD(var_s0,f32*,0)=M2C_FIELD(var_s0,f32*,-0xC);
M2C_FIELD(var_s0,s32*,4)=var_a0;
M2C_FIELD(var_s0,f32*,8)=M2C_FIELD(var_s0,f32*,-4);
var_s1++; var_s0+=0x300; if(var_s1<10) goto loop_2;
}}
