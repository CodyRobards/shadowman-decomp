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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern float D_8007BB18; extern float D_8007BB10; extern float D_8007BB14;
extern short D_8007551C; extern int D_80075548; extern int D_8006A588;
extern float D_8006A590; extern float D_8006A594; extern float D_8006A598;
s32 func_80108B30();
s32 func_8022B114(s32, f32, f32, s32); s32 func_8023E724();
s32 func_802401D0(s32, s32, f32); s32 func_802645F0(); s32 func_80265E80();
s32 func_8026B618();
extern char D_2179CC[]; extern s8 D_80030E58; extern char D_80030EA8[]; extern char D_80030EB4[];
extern s32 D_800458F0; extern void *D_8005EA2C; extern char D_8006A510[];
extern s32 D_8006A5B4; extern s32 D_800752D0; extern char D_80075518[];
extern char D_80075568[]; extern char D_8007558C[]; extern char D_80075598[]; extern char D_8007BDE8[];
#define sp18 (*(s32 *)(sp + 0x18))
#define sp1C (*(s32 *)(sp + 0x1C))
#define sp20 (*(f32 *)(sp + 0x20))
#define sp28 (*(f32 *)(sp + 0x28))
#define sp2C (*(f32 *)(sp + 0x2C))
#define sp30 (*(f32 *)(sp + 0x30))
#define sp38 (*(f32 *)(sp + 0x38))
#define sp3C (*(f32 *)(sp + 0x3C))
#define sp40 (*(f32 *)(sp + 0x40))
#define sp48 (*(s32 *)(sp + 0x48))
#define sp4C (*(s32 *)(sp + 0x4C))
#define sp50 (*(s32 *)(sp + 0x50))
#define sp58 (*(s32 *)(sp + 0x58))
#define sp5C (*(s32 *)(sp + 0x5C))
#define sp60 (*(s32 *)(sp + 0x60))
void func_80265B68(s32 arg0) {
    u8 sp[0x50]; s32 *var_a0; s32 *var_a2; s32 var_a1;
    f32 temp_fs0, temp_ft0, temp_fv0;
    s32 *var_v0; void *temp_v0; s32 temp;
    func_8011BA20(&sp48, 0, 0xC); func_8011BA20(&sp58, 0, 0xC);
    if (arg0 != 0) {
        do { var_v0 = (s32 *)0x80070000; } while (0);
        if (arg0 != 1) {} else {
            sp18=sp58; sp1C=sp5C; sp20=sp60; var_a1=0xD;
            do { var_a2=D_80030EB4; } while (0); goto block_5;
        }
    } else {
        sp18=sp48; sp1C=sp4C; sp20=sp50; var_a1=9; var_a2=D_80030EA8;
block_5: func_8023E724(D_80075518,var_a1,var_a2,&sp28);
        do { do { do { var_v0=&D_800752D0; } while (0); } while (0); } while (0);
    }
    temp_fs0=*(f32 *)0x20DEC8; sp18=0; sp1C=0; sp20=temp_fs0; temp=*(s32 *)var_v0;
    if (temp != 0) {
        f32 var_fv0f_a1;
        sp28=M2C_FIELD(D_8005EA2C,f32 *,0); sp2C=M2C_FIELD(D_8005EA2C,f32 *,4); sp30=M2C_FIELD(D_8005EA2C,f32 *,8);
        do { func_80265E80(&sp28,arg0); } while (0);
        sp38=D_8007BB10-sp28; var_fv0f_a1=D_8007BB18-sp30; sp3C=D_8007BB14-sp2C; sp40=var_fv0f_a1; goto block_11;
    }
    if (*(s32 *)((arg0*4)+D_8007BDE8)!=0) { func_802645F0(arg0,&sp38,&sp28); sp38*=temp_fs0; sp3C*=temp_fs0; sp40*=temp_fs0; }
    else {
        f32 var_fv0f_a2; temp_v0=D_80075598+4; temp_fs0=M2C_FIELD(&sp18,f32 *,4); temp_ft0=M2C_FIELD(&sp18,f32 *,8);
        sp38=(temp_fs0*M2C_FIELD(temp_v0,f32 *,4))+(temp_ft0*M2C_FIELD(temp_v0,f32 *,8));
        sp3C=(temp_fs0*M2C_FIELD(temp_v0,f32 *,0x10))+(temp_ft0*M2C_FIELD(temp_v0,f32 *,0x14));
        var_fv0f_a2=(temp_fs0*M2C_FIELD(temp_v0,f32 *,0x1C))+(temp_ft0*M2C_FIELD(temp_v0,f32 *,0x20)); sp40=var_fv0f_a2;
block_11: ;
    }
    if (!(M2C_FIELD(((D_8007551C*0x38)+D_80075548),u16 *,4)&0x20)) {
        D_8006A5B4=3;
        if (D_800458F0!=0) { var_a0=D_80075568; func_802401D0(var_a0,&sp28,1.0f); }
        else { var_a0=D_8007558C; func_802401D0(var_a0,&sp28,1.0f); }
        if (D_8006A588!=0) { sp28=D_8006A590; sp2C=D_8006A594; sp30=D_8006A598; }
    }
    if (func_802A5EC4(&sp28,&sp38,D_2179CC,0,0,0)!=0) {
        func_8026B618(arg0,1); func_8026B718(arg0,0); temp_fv0=*(f32 *)0x20DECC;
        D_80030E58=1; func_8022B114(3,temp_fv0,temp_fv0,0); return;
    }
    if (func_80108B30()==0) func_80109DB4(1);
    func_802A6548(D_8007558C,0x44);
}
