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

extern int D_80036B90;
extern int D_80036B94;
extern float D_80036B98;
extern int D_80036B84;
extern int D_80036B88;
extern float D_80036B8C;
extern float D_8007BB18;
extern float D_8007BB10;
extern float D_8007BB14;
extern short D_8007551C;
extern int D_80075548;
extern int D_8006A588;
extern float D_8006A590;
extern float D_8006A594;
extern float D_8006A598;
s32 func_8023E724();
s32 func_802401D0();
s32 func_802645F0();
s32 func_80265E80();
s32 func_8026B618();
s32 func_802A5EC4();
s32 func_802A6548();
extern char D_21784C[];
extern char D_80030EA4[];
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

typedef struct { f32 x, y, z; } F32x3;
void func_80265858(s32 arg0) {
    s32 sp18[3];
    f32 sp20;
    f32 sp28[3];
    f32 sp38[3];
    s32 var_a1;
    f32 temp_fs0;
    f32 temp_ft0;
    f32 temp_fv0f;
    f32 var_fv0f;
    s32 *var_v0;
    void *temp_v0;
    f32 temp;
    s32 temp2;

    if (arg0 != 0) {
        var_v0 = (s32 *)0x80070000;
        if (arg0 != 1) {/*__repair_loop_weight*/do {

  temp2 = *var_v0;} while (0);
        } else {
            sp18[1] = D_80036B90;
            sp18[2] = D_80036B94;
            do { sp20 = D_80036B98; } while (0);
            var_a1 = 0xD;
            func_8023E724(D_80075518, var_a1, &sp18[1], sp28);
            temp2 = *(&D_800752D0);
        }
    } else {
        sp18[1] = D_80036B84;
        sp18[2] = D_80036B88;
        do { sp20 = D_80036B8C; } while (0);
        var_a1 = 9;
        do { func_8023E724(D_80075518, var_a1, &sp18[1], sp28); } while (0);
        temp2 = *(&D_800752D0);
    }
    temp = *(f32 *)0x20DEC4;
    temp_fs0 = temp;
    sp18[2] = 0;
    sp18[1] = 0;
    sp20 = temp_fs0;
    if (temp2 != 0) {
        *(F32x3 *)&sp28[0] = *(F32x3 *)((char *)(D_8005EA2C) + 0x0);
        func_80265E80(sp28, arg0);
        var_fv0f = D_8007BB18 - sp28[2];
        sp38[0] = D_8007BB10 - sp28[0];
        sp38[1] = D_8007BB14 - sp28[1];
        goto block_11;
    }
    if (*((arg0 * 4) + D_8007BDE8) != 0) {
        func_802645F0(arg0, sp38, sp28);
        sp38[0] *= temp_fs0;
        sp38[1] *= temp_fs0;
        sp38[2] *= temp_fs0;
    } else {
        temp_v0 = D_80075598 + 4;
        temp_fv0f = M2C_FIELD(&sp18[1], f32 *, 4);
        temp_ft0 = M2C_FIELD(&sp18[1], f32 *, 8);
        var_fv0f = (temp_fv0f * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x20));
        sp38[1] = (temp_fv0f * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x14));
        sp38[0] = (temp_fv0f * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 8));
block_11:
        sp38[2] = var_fv0f;
    }
    if (!(M2C_FIELD(((D_8007551C * 0x38) + D_80075548), u16 *, 4) & 0x20)) {
        D_8006A5B4 = 3;
        if (D_800458F0 != 0) {
            func_802401D0(D_80075568);
        } else {
            func_802401D0(D_8007558C);
        }
        if (D_8006A588 != 0) {
            sp28[0] = D_8006A590;
            sp28[1] = D_8006A594;
            sp28[2] = D_8006A598;
        }
    }
    if (func_802A5EC4(sp28, sp38, D_21784C, 0, 0, 0) == 0) {
        func_802A6548(sp28, 0x48);
        *(arg0 + D_80030EA4) = 0;
    } else {
        *(arg0 + D_80030EA4) = 1;
    }
    func_8026B618(arg0, 1);
}
