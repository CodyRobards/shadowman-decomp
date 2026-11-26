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

s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80239F50(); /* extern */
M2C_UNK func_8026E4E8(void *, M2C_UNK);             /* extern */
extern f32 D_80074BC0;

void func_80258F60(void *arg0) {
    s32 sp24;
    s32 sp28;
    M2C_UNK sp10;
    f32 sp18;
    f32 sp20;
    f32 temp_a3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    s32 temp_v1;
    s32 var_v1;
    void *temp_s0;
    void *temp_s1;
    void *var_a0;

    func_8011BA20(&sp10, 0, 0xC);
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 < 2) {
            if (temp_v1 != 0) {
                return;
            }
            var_v1 = 1;
            if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 0) {
                var_v1 = 3;
            }
            M2C_FIELD(temp_s0, s32 *, 0) = var_v1;
            if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 0x7F) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
            }
            temp_fv0 = *(f32 *)0x203878;
            temp_a3 = M2C_FIELD(temp_s1, f32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 4) = temp_a3;
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
            M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0;
            sp18 = -temp_fv0;
            func_80239F50(&sp10, &sp20, temp_s1 + 0x34, temp_a3);
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + sp20);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + sp24);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) + sp28);
            if (M2C_FIELD(temp_s0, s32 *, 0) == 3) {
                var_a0 = temp_s1 + 0x24;
                goto block_15;
            }
        } else {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x10) - (D_80074BC0 * *(f32 *)0x203884);
                M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0_2;
                if (temp_fv0_2 < 0.0f) {
                    M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
                    M2C_FIELD(temp_s0, s32 *, 0) = 2;
                }
                goto block_20;
            }
            temp_fv0_3 = M2C_FIELD(temp_s0, f32 *, 0x10) + (D_80074BC0 * *(f32 *)0x20387C);
            temp_fv0f = *(f32 *)0x203880;
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0_3;
            if (temp_fv0f < temp_fv0_3) {
                M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0f;
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
            }
block_20:
            sp18 = -M2C_FIELD(temp_s0, f32 *, 0x10);
            func_80239F50(&sp10, &sp20, temp_s1 + 0x34);
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + sp20);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + sp24);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) + sp28);
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_v1) {
        func_8026E4E8(temp_s0 + 4, 0x7F);
        var_a0 = temp_s1 + 0x24;
        M2C_FIELD(temp_s0, s32 *, 0) = 3;
block_15:
        M2C_FIELD(temp_s0, s32 *, 0x14) = func_80109918(var_a0, 0x7F, 0xED);
    }
}
