/* machine draft corrected to valid C */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
f32 func_8011B7E0(f32,f32); M2C_UNK func_8011BA20(f32*,M2C_UNK,M2C_UNK);
extern s32 D_800458F0,D_80052770,D_8007555C; extern M2C_UNK D_80075518,D_80075568; extern void *D_8007BDF0,*D_8007BE2C;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCB58_a;

void func_802BCB58(void) {
u8 sp[72]; f32 *p; f32 t0,t1,t2,t3,t4,t5; s32 i; void **vp; void *a,*b,*c,*d;
#define sp10 (*(f32*)(sp+0x10))
#define sp14 (*(f32*)(sp+0x14))
#define sp18 (*(s32*)(sp+0x18))
#define sp20 (*(f32*)(sp+0x20))
#define sp24 (*(f32*)(sp+0x24))
#define sp28 (*(f32*)(sp+0x28))
func_8011BA20(&sp10,0,0xC);
if(D_8007BDF0!=NULL){if(D_8007BDF0==D_8007BE2C){if(D_800458F0!=0)goto block_3;
t0=M2C_FIELD(D_8007BDF0,f32*,0)-M2C_FIELD(&D_80075568,f32*,0x24);sp20=t0;
t1=M2C_FIELD(D_8007BDF0,f32*,4)-M2C_FIELD(&D_80075568,f32*,0x28);sp24=t1;
t2=M2C_FIELD(D_8007BDF0,f32*,8)-M2C_FIELD(&D_80075568,f32*,0x2C);
t3=sqrtf(t0*t0+t2*t2);sp28=t2;
if(t3!=0.0f){t4=*(f32*)0x21808C;sp10=func_8011B7E0(-t1,t3)*t4;
if(sp28!=0.0f)sp14=func_8011B7E0(sp20,sp28)*t4;
else sp14=(f32)(((f64)sp20/(f64)sp28)**(f64*)0x218098);
if(sp14<*(f32*)0x2180A0)sp14+=*(f32*)0x2180A4;
if(*(f32*)0x2180A8<sp14)sp14-=*(f32*)0x2180AC;
i=0;if(M2C_FIELD(&D_80052770,s32*,4)>0)do{a=(5*0x30)+M2C_FIELD(&D_80075518,s32*,0x44);t5=(((Rec_func_802BCB58_a *) a)->m2C);i++;(((Rec_func_802BCB58_a *) a)->m2C)=t5+((*(f32*)0x2180B0-t5)**(f32*)0x2180B4);}while(i<M2C_FIELD(&D_80052770,s32*,4));
b=(5*0x30)+D_8007555C;M2C_FIELD(b,f32*,0x20)=sp10;M2C_FIELD(b,f32*,0x24)=sp14;M2C_FIELD(b,s32*,0x28)=sp18;}}else goto block_4;}else goto block_4;
block_3:
block_4:
i=5*0x30;c=i+M2C_FIELD(&D_80075518,s32*,0x44);t0=M2C_FIELD(c,f32*,0x2C);
if(t0==0.0f){vp=&D_8007BE2C;if(D_8007BDF0!=NULL)*vp=D_8007BDF0;}
else {M2C_FIELD(c,f32*,0x2C)=t0-t0**(f32*)0x218084;d=i+M2C_FIELD(&D_80075518,s32*,0x44);if(fabsf(M2C_FIELD(d,f32*,0x2C))<*(f32*)0x218088){M2C_FIELD(d,f32*,0x2C)=0.0f;M2C_FIELD(i+M2C_FIELD(&D_80075518,s32*,0x44),f32*,0x20)=0.0f;M2C_FIELD(i+M2C_FIELD(&D_80075518,s32*,0x44),f32*,0x24)=0.0f;M2C_FIELD(i+M2C_FIELD(&D_80075518,s32*,0x44),f32*,0x28)=0.0f;vp=(void**)0x80080000;*vp=D_8007BDF0;}}
}
