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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
f32 func_802369D8(M2C_UNK *, void *);               /* extern */
M2C_UNK func_80254770(void *, M2C_UNK);             /* extern */
extern s32 D_8002DC40;
extern s32 D_80074BB0;
extern f32 D_80074BC0;
extern M2C_UNK D_8007558C;

void func_8024ACE0(void *arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1f;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s2;
    void *temp_v0;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    func_80254770(temp_s1, 0x471C4000);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 2) {
        if (temp_v1 < 3) {
            if (temp_v1 != 1) {
                return;
            }
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x18) + (D_80074BC0 * *(f32 *)0x202E3C);
            temp_fv0f = *(f32 *)0x202E40;
            D_8002DC40 = temp_v1;
            M2C_FIELD(temp_s0, f32 *, 0x18) = temp_fv0;
            if (temp_fv0f <= temp_fv0) {
                M2C_FIELD(temp_s0, f32 *, 0x18) = temp_fv0f;
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                if (M2C_FIELD(arg0, s16 *, 0x14) == 0x21F) {
                    func_80109318(0x183, temp_s1 + 0x24, 0);
                }
                if (M2C_FIELD(arg0, s16 *, 0x14) == 0x164) {
                    func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x1C));
                    M2C_FIELD(temp_s0, s32 *, 0x1C) = 0;
                }
            }
            goto block_26;
        }
        if ((temp_v1 == 3) && (temp_s1_2 = temp_s1 + 0x24, D_8002DC40 = 1, (*(f32 *)0x202E30 < func_802369D8(&D_8007558C, temp_s1_2)))) {
            if (M2C_FIELD(arg0, s16 *, 0x14) == 0x164) {
                M2C_FIELD(temp_s0, s32 *, 0x1C) = func_80109918(temp_s1_2, 0x7F, 0xF4);
            }
            M2C_FIELD(temp_s0, s32 *, 0) = 2;
            if (M2C_FIELD(arg0, s16 *, 0x14) == 0x21F) {
                func_80109318(0x184, temp_s1_2, 0);
            }
            if (D_80074BB0 == 0xE) {
                func_80109318(-1, temp_s1_2, 0);
            }
        }
    } else {
        temp_fv1 = M2C_FIELD(temp_s0, f32 *, 0x18);
        temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x18) - (D_80074BC0 * *(f32 *)0x202E34);
        D_8002DC40 = 1;
        M2C_FIELD(temp_s0, f32 *, 0x18) = temp_fv0_2;
        if (temp_fv0_2 <= 0.0f) {
            M2C_FIELD(temp_s0, f32 *, 0x18) = 0.0f;
            M2C_FIELD(temp_s0, s32 *, 0) = 0;
            if (D_80074BB0 == 0xE) {
                func_80109318(0x1CE, temp_s1 + 0x24, 0);
            }
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(temp_s0, f32 *, 0xC);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 0x10);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x14);
            if (M2C_FIELD(arg0, s16 *, 0x14) == 0x164) {
                func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x1C));
                M2C_FIELD(temp_s0, s32 *, 0x1C) = 0;
            }
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x14) == 0x21F) {
                temp_fv0f_2 = *(f32 *)0x202E38;
                if ((temp_fv0f_2 < temp_fv1) && (temp_fv0_2 <= temp_fv0f_2)) {
                    func_80109318(0x182, temp_s1 + 0x24, 0);
                }
            }
block_26:
            temp_fv1f = M2C_FIELD(temp_s0, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0xC);
            sp10 = temp_fv1f;
            sp14 = M2C_FIELD(temp_s0, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0x10);
            sp18 = M2C_FIELD(temp_s0, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0x14);
            temp_v0 = temp_s1 + 0x34;
            temp_ft1 = M2C_FIELD(&sp10, f32 *, 4);
            temp_ft0f = M2C_FIELD(&sp10, f32 *, 8);
            temp_ft0 = (temp_fv1f * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 8));
            sp20 = temp_ft0;
            sp24 = (temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x14));
            sp28 = (temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x20));
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) + temp_ft0);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) + sp24);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x14) + sp28);
        }
    }
}
