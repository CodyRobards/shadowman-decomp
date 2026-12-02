typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
M2C_UNK func_8011BA20(f32 *, M2C_UNK, M2C_UNK);
M2C_UNK func_8023B714(f32 *, f32 *, void *);
M2C_UNK func_8023E724(M2C_UNK *, s32, f32 *, f32 *);
M2C_UNK func_802401D0(M2C_UNK *, f32 *, f32);
M2C_UNK func_802645F0(s32, f64 *, f32 *);
M2C_UNK func_80265E80(f32 *, s32);
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);
M2C_UNK func_8026B618(s32, M2C_UNK);
M2C_UNK func_8026B718(s32, M2C_UNK);
M2C_UNK func_80299D50(M2C_UNK, f32 *, s32 *, M2C_UNK, f32, s32);
s32 func_802A5EC4(f32 *, f32 *, M2C_UNK *, M2C_UNK, s32, s32);
M2C_UNK func_802AAD2C(f32 *, f32 *, s32, M2C_UNK *, s32);
extern M2C_UNK D_209890, D_20DE20, D_2177EC, D_21782C, D_80030E5C, D_8006A510, D_80075518, D_80075568, D_8007558C, D_80075598, D_8007BB10;
extern s32 D_80044FB8,D_800458F0,D_8006A5B4,D_80072BC8,D_80072BCC,D_80074BB0,D_800752D0,D_800755F8,D_8007BD90,D_8007BDE8,D_8007BDEC;
extern void *D_8005EA2C;
void func_80264698(s32 arg0) {
u8 sp[336];
u32 temp;
#define sp18 (*(f32 *)(sp+0x18))
#define sp1C (*(s32 *)(sp+0x1C))
#define sp20 (*(f32 *)(sp+0x20))
#define sp28 (*(f32 *)(sp+0x28))
#define sp2C (*(f32 *)(sp+0x2C))
#define sp30 (*(f32 *)(sp+0x30))
#define sp38 (*(f64 *)(sp+0x38))
#define sp3C (*(s32 *)(sp+0x3C))
#define sp40 (*(f32 *)(sp+0x40))
#define sp48 (*(f32 *)(sp+0x48))
#define sp78 (*(f32 *)(sp+0x78))
#define sp7C (*(s32 *)(sp+0x7C))
#define sp80 (*(s32 *)(sp+0x80))
#define sp88 (*(f32 *)(sp+0x88))
#define sp118 (*(f32 *)(sp+0x118))
#define sp128 (*(s32 *)(sp+0x128))
#define sp12C (*(s32 *)(sp+0x12C))
#define sp130 (*(s32 *)(sp+0x130))
M2C_UNK *v0; f32 fs0; s32 s0,v1,a1,a2; M2C_UNK *a0,*a3; f32 ft0,ft1; u32 i;
void *p;
temp = (u32)&D_80030E5C;
p=(void *)(arg0*12+temp);
sp18=M2C_FIELD(p,f32*,0); sp1C=M2C_FIELD(p,s32*,4);sp20=M2C_FIELD(p,f32*,8);
if(arg0==0){a1=9;goto L0;} if(arg0==1){a1=13;L0:func_8023E724(&D_80075518,a1,&sp18,&sp28);v0=&D_80044FB8;}else v0=(s32*)0x80040000;
if(*v0)sp2C+=*(f32*)0x20DE2C;
fs0=*(f32*)0x20DE30;sp18=0;sp1C=0;sp20=fs0;
if(D_800752D0){sp28=M2C_FIELD(D_8005EA2C,f32*,0);sp2C=M2C_FIELD(D_8005EA2C,f32*,4);sp30=M2C_FIELD(D_8005EA2C,f32*,8);func_80265E80(&sp28,arg0);sp38=M2C_FIELD(&D_8007BB10,f32*,0)-sp28;sp3C=M2C_FIELD(&D_8007BB10,f32*,4)-sp2C;sp40=M2C_FIELD(&D_8007BB10,f32*,8)-sp30;}
else if((&D_8007BDE8)[arg0]){func_802645F0(arg0,&sp38,&sp28);sp38=(f32)sp38*fs0;sp3C*=fs0;sp40*=fs0;}
else if(!D_800755F8){ft0=M2C_FIELD(&sp18,f32*,4);ft1=M2C_FIELD(&sp18,f32*,8);p=(void*)((u32)&D_80075598+4);sp38=ft0*M2C_FIELD(p,f32*,4)+ft1*M2C_FIELD(p,f32*,8);sp3C=ft0*M2C_FIELD(p,f32*,16)+ft1*M2C_FIELD(p,f32*,20);sp40=ft0*M2C_FIELD(p,f32*,28)+ft1*M2C_FIELD(p,f32*,32);}
else {sp78=M2C_FIELD(&D_80075568,f32*,24);sp7C=M2C_FIELD(&D_80075568,s32*,28);sp80=M2C_FIELD(&D_80075568,s32*,32);sp78-=*(f32*)0x20DE34;func_8023B714(&sp78,&sp48,(void *)((u32)&D_80075568+36));ft0=M2C_FIELD(&sp18,f32*,4);ft1=M2C_FIELD(&sp18,f32*,8);sp38=sp18*sp48+ft0*M2C_FIELD(&sp48,f32*,4)+ft1*M2C_FIELD(&sp48,f32*,8);sp3C=sp18*M2C_FIELD(&sp48,f32*,12)+ft0*M2C_FIELD(&sp48,f32*,16)+ft1*M2C_FIELD(&sp48,f32*,20);sp40=sp18*M2C_FIELD(&sp48,f32*,24)+ft0*M2C_FIELD(&sp48,f32*,28)+ft1*M2C_FIELD(&sp48,f32*,32);}
D_8007BD90=0;
if(M2C_FIELD(((D_80074BB0*0x34)+(u32)&D_209890),s16*,8)==1){func_8026B618(arg0,2);func_8026B718(arg0,0);if(!(M2C_FIELD(((M2C_FIELD(&D_80075518,s16*,4)*0x38)+M2C_FIELD(&D_80075518,s32*,0x30)),u16*,4)&0x20)){D_8006A5B4=3;a0=D_800458F0?&D_80075568:&D_8007558C;func_802401D0(a0,&sp28,1.0f);if(M2C_FIELD(&D_8006A510,s32*,0x78)){sp28=M2C_FIELD(&D_8006A510,f32*,0x80);sp2C=M2C_FIELD(&D_8006A510,f32*,0x84);sp30=M2C_FIELD(&D_8006A510,f32*,0x88);}}
if(arg0==0){a2=D_8007BDE8;a3=(void*)0x210000;func_802AAD2C(&sp28,&sp38,a2,a3,0);}else if(arg0==1){a3=&D_21782C;a2=D_8007BDEC;func_802AAD2C(&sp28,&sp38,a2,a3,0);}func_80268E6C(4,-0x2710);return;}
if(!(M2C_FIELD(((M2C_FIELD(&D_80075518,s16*,4)*0x38)+M2C_FIELD(&D_80075518,s32*,0x30)),u16*,4)&0x20)){D_8006A5B4=3;a0=D_800458F0?&D_80075568:&D_8007558C;func_802401D0(a0,&sp28,1.0f);if(M2C_FIELD(&D_8006A510,s32*,0x78)){sp28=M2C_FIELD(&D_8006A510,f32*,0x80);sp2C=M2C_FIELD(&D_8006A510,f32*,0x84);sp30=M2C_FIELD(&D_8006A510,f32*,0x88);}}
s0=func_802A5EC4(&sp28,&sp38,&D_2177EC,0,0,0);func_8026B618(arg0,1);func_8026B718(arg0,0);
if(s0){func_8011BA20(&sp118,0,12);switch (arg0) {
    case 0:
        sp78=*(f32*)0x20DE38;
        sp7C=*(s32*)0x20DE3C;
        sp80=*(s32*)0x20DE40;
        break;
    case 1:
        sp7C=0;
        sp78=*(f32*)0x20DE44;
        sp80=*(s32*)0x20DE48;
        break;
}
if(arg0==0){func_8023E724(&D_80075518,D_80072BC8,&sp78,&sp118);for(i=0;i<12;i++)((f32*)&sp88)[i]=*(f32*)((D_80072BC8<<6)+M2C_FIELD(&D_80075518,s32*,0x40)+i*4);}
else if(arg0==1){func_8023E724(&D_80075518,D_80072BCC,&sp78,&sp118);for(i=0;i<12;i++)((f32*)&sp88)[i]=*(f32*)((D_80072BCC<<6)+M2C_FIELD(&D_80075518,s32*,0x40)+i*4);}
sp128=M2C_FIELD(&D_20DE20,s32*,0);sp12C=M2C_FIELD(&D_20DE20,s32*,4);sp130=M2C_FIELD(&D_20DE20,s32*,8);func_80299D50(3,&sp118,&sp128,0x40000000,*(f32*)0x20DE4C,1);}
#undef sp18
#undef sp1C
#undef sp20
#undef sp28
#undef sp2C
#undef sp30
#undef sp38
#undef sp3C
#undef sp40
#undef sp48
#undef sp78
#undef sp7C
#undef sp80
#undef sp88
#undef sp118
#undef sp128
#undef sp12C
#undef sp130
}
