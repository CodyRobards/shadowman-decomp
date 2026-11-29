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
extern float D_8007BB18;
extern float D_8007BB10;
extern float D_8007BB14;
extern short D_8007551C;
extern int D_80075548;
extern int D_8006A588;
extern float D_8006A590;
extern float D_8006A594;
extern float D_8006A598;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023E724();
s32 func_802401D0(s32, s32, f32);
s32 func_802645F0();
s32 func_80265E80();
s32 func_8026B618();
s32 func_802A5EC4();
s32 func_802A6548();
extern char D_20DEF0[];
extern char D_20DEFC[];
extern char D_21794C[];
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern char D_8006A510[];
extern s32 D_8006A5B4;
extern s32 D_800752D0;
extern char D_80075518[];
extern char D_80075568[];
extern char D_8007558C[];
extern char D_80075598[];
extern char D_8007BDE8[];

void func_802668BC(s32 arg0) {
    s32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    s32 sp48[3];
    s32 sp58[3];
    s32 var_a1;
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f9;
    f32 var_f9;
    s32 *var_v0;
    void *temp_v0;

    sp48[0] = M2C_FIELD(D_20DEF0, s32 *, 0);
    sp48[1] = M2C_FIELD(D_20DEF0, s32 *, 4);
    sp48[2] = M2C_FIELD(D_20DEF0, f32 *, 8);
    sp58[0] = M2C_FIELD(D_20DEFC, s32 *, 0);
    sp58[1] = M2C_FIELD(D_20DEFC, s32 *, 4);
    sp58[2] = M2C_FIELD(D_20DEFC, f32 *, 8);
    if (arg0 != 0) {
        s32 var_a1_arm;
        var_v0 = (s32 *)0x80070000;
        if (arg0 != 1) {

        } else {
            sp18[0] = M2C_FIELD(D_20DEFC, s32 *, 0);
            sp18[1] = M2C_FIELD(D_20DEFC, s32 *, 4);
            sp18[2] = M2C_FIELD(D_20DEFC, f32 *, 8);
            var_a1_arm = 0xD;
            goto block_5;
        }
    } else {
        sp18[0] = sp48[0];
        sp18[1] = sp48[1];
        sp18[2] = sp48[2];
        var_a1 = 9;
block_5:
        func_8023E724(D_80075518, var_a1, sp18, sp28);
        var_v0 = &D_800752D0;
    }
    temp_f20 = *(f32 *)0x20DF08;
    sp18[0] = 0;
    sp18[1] = 0;
    sp18[2] = temp_f20;
    if (*var_v0 != 0) {
        f32 var_f9_arm;
        sp28[0] = M2C_FIELD(D_8005EA2C, f32 *, 0);
        sp28[1] = M2C_FIELD(D_8005EA2C, f32 *, 4);
        sp28[2] = M2C_FIELD(D_8005EA2C, f32 *, 8);
        do { do { do { func_80265E80(sp28, arg0); } while (0); } while (0); } while (0);
        var_f9_arm = D_8007BB18 - sp28[2];
        sp38[0] = D_8007BB10 - sp28[0];
        sp38[1] = D_8007BB14 - sp28[1];
        goto block_11;
    }
    if (*(s32 *)((arg0 * 4) + D_8007BDE8) != 0) {
        do { do { do { func_802645F0(arg0, sp38, sp28); } while (0); } while (0); } while (0);
        sp38[0] *= temp_f20;
        sp38[1] *= temp_f20;
        sp38[2] *= temp_f20;
    } else {
        temp_v0 = D_80075598 + 4;
        temp_f9 = M2C_FIELD(sp18, f32 *, 4);
        temp_f4 = M2C_FIELD(sp18, f32 *, 8);
        var_f9 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x20));
        sp38[0] = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 8));
        sp38[1] = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x14));
block_11:
        sp38[2] = var_f9;
    }
    if (!(M2C_FIELD(((D_8007551C * 0x38) + D_80075548), u16 *, 4) & 0x20)) {
        D_8006A5B4 = 3;
        if (D_800458F0 != 0) {
            func_802401D0(D_80075568, sp28, 1.0f);
        } else {
            func_802401D0(D_8007558C, sp28, 1.0f);
        }
        if (D_8006A588 != 0) {
            sp28[0] = D_8006A590;
            sp28[1] = D_8006A594;
            sp28[2] = D_8006A598;
        }
    }
    if (func_802A5EC4(sp28, sp38, D_21794C, 0, 0, 0) == 0) {
        func_802A6548(sp28, 0x48);
    }
    do { do { do { func_8026B618(arg0, 1); } while (0); } while (0); } while (0);
}
