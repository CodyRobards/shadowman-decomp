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

M2C_UNK func_8011BA20(s32 *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_80239A3C(f32);                         /* extern */
M2C_UNK func_8023E724(M2C_UNK *, M2C_UNK, s32 *, M2C_UNK *); /* extern */
extern M2C_UNK D_8002D390;
extern s32 D_8002D424;
extern s32 D_80030C74;
extern s8 D_80059098;
extern s8 D_80059099;
extern f32 D_800751A4;
extern s32 D_800752D0;
extern s32 D_800753E4;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern u8 D_8007DB85;

void func_80263DFC(void *arg0) {
    s32 sp10;
    s32 sp14;
    f32 sp18;
    M2C_UNK sp20;
    f32 sp24;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    s32 var_v0;
    s32 var_v0_3;
    s8 *var_v0_2;
    s8 temp_v1;

    func_8011BA20(&sp10, 0, 0xC);
    if (D_80059098 >= 0xB) {
        var_v0 = D_80059098 - 0xA;
        goto block_3;
    }
    var_v0 = D_80059098 + 0xA;
    if (D_80059098 < -0xA) {
block_3:
        var_f2 = (f32) var_v0 * *(f32 *)0x20DDCC;
        var_v0_2 = (s8 *)0x80060000;
    } else {
        var_f2 = 0.0f;
        var_v0_2 = &D_80059099;
    }
    temp_v1 = *var_v0_2;
    if (temp_v1 >= 0xB) {
        var_v0_3 = temp_v1 - 0xA;
        goto block_8;
    }
    var_v0_3 = temp_v1 + 0xA;
    if (temp_v1 < -0xA) {
block_8:
        var_f1 = (f32) var_v0_3 * *(f32 *)0x20DDD0;
    } else {
        var_f1 = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) - var_f2);
    if (D_8007DB85 == 1) {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x24) - var_f1;
    } else {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x24) + var_f1;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = var_f0;
    func_8023E724(&D_80075518, 5, &sp10, &sp20);
    sp24 -= *(f32 *)0x20DDD4;
    func_80239A3C(M2C_FIELD(&D_80075568, f32 *, 0x1C));
    sp14 = 0;
    temp_f2 = M2C_FIELD(&sp10, f32 *, 4);
    sp18 = *(f32 *)0x20DDD8;
    temp_f4 = M2C_FIELD(&sp10, f32 *, 8);
    sp10 = 0;
    sp30 = (temp_f2 * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_f4 * M2C_FIELD(&D_8002D390, f32 *, 8));
    sp34 = (temp_f2 * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(&D_8002D390, f32 *, 0x14));
    sp38 = (temp_f2 * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(&D_8002D390, f32 *, 0x20));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + (sp24 - M2C_FIELD(&D_80075568, f32 *, 4)));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + sp30);
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + sp34);
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x14) + sp38;
    temp_f0 = M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f2_2 + (M2C_FIELD(arg0, f32 *, 0xC) - temp_f2_2));
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f4_2;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f0 + (M2C_FIELD(arg0, f32 *, 0x10) - temp_f0));
    temp_f4_3 = M2C_FIELD(arg0, f32 *, 8);
    temp_f9 = M2C_FIELD(arg0, f32 *, 0x18);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x1C);
    temp_f5 = *(f32 *)0x20DDDC;
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f4_3 + (temp_f4_2 - temp_f4_3));
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f9 + (M2C_FIELD(arg0, f32 *, 0x24) - temp_f9));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_f0_2 + (M2C_FIELD(arg0, f32 *, 0x28) - temp_f0_2));
    if (temp_f5 < M2C_FIELD(arg0, f32 *, 0x24)) {
        M2C_FIELD(arg0, f32 *, 0x24) = temp_f5;
    }
    temp_f1 = *(f32 *)0x20DDE0;
    if (M2C_FIELD(arg0, f32 *, 0x24) < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x24) = temp_f1;
    }
    if (temp_f5 < M2C_FIELD(arg0, f32 *, 0x18)) {
        M2C_FIELD(arg0, f32 *, 0x18) = temp_f5;
    }
    if (M2C_FIELD(arg0, f32 *, 0x18) < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x18) = temp_f1;
    }
    if (D_8002D424 & 0x8000) {
        if (!(M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 4)) {
            M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) D_800751A4;
        } else {
            M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) -M2C_FIELD(arg0, f32 *, 0x1C);
        }
        D_80030C74 = 3;
        D_800752D0 = 0;
        D_800753E4 = 0;
    }
}
