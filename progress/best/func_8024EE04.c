/* arg0 cached field pointer ordering */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK func_80109318(M2C_UNK,void*,M2C_UNK); f32 func_802369D8(M2C_UNK*,void*); M2C_UNK func_80254840(void*,f32);
extern M2C_UNK D_80052770; extern s32 D_80074BB0; extern f32 D_80074BC0; extern M2C_UNK D_8007558C;
typedef struct {s32 f0; f32 f4; s32 f8; s32 fC;} Rec0;
typedef struct {u8 pad0[0x1c]; f32 f1c; u8 pad20[0x4c]; void *f6c; u8 pad70[0xa]; s16 f7a;} Rec1;
typedef struct {u8 pad0[8]; Rec1 *p8; void *pc; u8 pad10[4]; s16 p14;} Arg;
void func_8024EE04(Arg *arg0) {
M2C_UNK var_a0; f32 temp_fv0,temp_fv0_2,temp_fv0_3,temp_fv0f,temp_fv0f_2,temp_fv0f_3,temp_fv1,temp_fv1_2,temp_fv1_3;
s32 *var_v1; s32 var_v0; void *temp_a1,*temp_s0; Rec1 *temp_s1; void *temp_s3,*var_a1;
temp_s1=arg0->p8; temp_s3=(u8*)temp_s1+0x24; temp_s0=temp_s1->f6c;
temp_fv0f=func_802369D8(&D_8007558C,temp_s3);
temp_a1=arg0->pc;
switch(((Rec0*)temp_s0)->f0) {
case 0: break;
case 2:
var_v1=&D_80052770+4;
if(((Rec0*)temp_s0)->fC<=0 && *(f32*)0x2030C8<temp_fv0f){
if(temp_s1->f7a==0 || arg0->p14!=0x1D1){
((Rec0*)temp_s0)->fC=0; ((Rec0*)temp_s0)->f0=3;
if(M2C_FIELD(temp_a1,u8*,0x28)==3){var_a0=0x14C;var_a1=temp_s3;goto block_40;}
if(D_80074BB0!=3 && ((var_v0=1,D_80074BB0<4)||(var_v0=0x13,D_80074BB0!=0x11))){var_a0=0x154;if(D_80074BB0!=var_v0){var_a1=(u8*)temp_s1+0x24;goto block_40;}}
}else{((Rec0*)temp_s0)->f0=5;var_v1=&D_80052770+4;goto block_16;}
}else{
block_16:
((Rec0*)temp_s0)->fC-=*var_v1;
if(((Rec0*)temp_s0)->f8!=0){temp_fv1=temp_s1->f1c;if(temp_fv1-((Rec0*)temp_s0)->f4<*(f32*)0x2030CC)temp_s1->f1c=temp_fv1+D_80074BC0**(f32*)0x2030D0;}
else{temp_fv1_2=temp_s1->f1c;if(*(f32*)0x2030D4<temp_fv1_2-((Rec0*)temp_s0)->f4)temp_s1->f1c=temp_fv1_2-D_80074BC0**(f32*)0x2030D8;}
}break;
case 3:
if(((Rec0*)temp_s0)->fC>0)((Rec0*)temp_s0)->f0=2;
temp_fv1_3=temp_s1->f1c;temp_fv0=((Rec0*)temp_s0)->f4;
if(temp_fv0<temp_fv1_3){temp_fv0_2=temp_fv1_3-D_80074BC0**(f32*)0x2030DC;temp_s1->f1c=temp_fv0_2;temp_fv0f_2=((Rec0*)temp_s0)->f4;
if(temp_fv0_2<=temp_fv0f_2){((Rec0*)temp_s0)->f0=0;temp_s1->f1c=temp_fv0f_2;if(D_80074BB0!=((Rec0*)temp_s0)->f0){if(D_80074BB0<4)goto block_32;else goto block_35;}goto block_37;}
}else if(temp_fv1_3<=temp_fv0){temp_fv0_3=temp_fv1_3+D_80074BC0**(f32*)0x2030E0;temp_s1->f1c=temp_fv0_3;temp_fv0f_3=((Rec0*)temp_s0)->f4;
if(temp_fv0f_3<=temp_fv0_3){((Rec0*)temp_s0)->f0=0;temp_s1->f1c=temp_fv0f_3;
if(D_80074BB0!=((Rec0*)temp_s0)->f0){if(D_80074BB0<4){block_32:if(D_80074BB0!=1){}else goto block_37;}else{block_35:if(D_80074BB0==0x11||D_80074BB0==0x13)goto block_37;}}else{block_37:var_a0=0x1C3;if(M2C_FIELD(temp_a1,u8*,0x28)!=2)var_a0=0x167;var_a1=(u8*)temp_s1+0x24;goto block_40;}}
}break;
block_40:func_80109318(var_a0,var_a1,0);break;
}
if(((Rec0*)temp_s0)->f0!=0)func_80254840(temp_s1,40000.0f);
}
