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

M2C_UNK func_80109318(s16, void *, M2C_UNK);        /* extern */
s32 func_80109918(M2C_UNK *, M2C_UNK, s16);         /* extern */
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80239FCC(M2C_UNK *, M2C_UNK *, void *); /* extern */
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, s32, f32 *, void *); /* extern */
M2C_UNK func_8025D960(M2C_UNK *);                   /* extern */
M2C_UNK func_802A64B0(M2C_UNK *, M2C_UNK);          /* extern */
s32 func_802A6650(void *);                          /* extern */
extern M2C_UNK D_80036B1C;
extern s32 D_800458F0;
extern u16 D_8005EA0E;
extern M2C_UNK D_80075574;
extern M2C_UNK *D_8007BD60;
extern M2C_UNK *D_8007BD64;

M2C_UNK *func_802A5EC4(void *arg0, void *arg1, void *arg2, s8 arg3, s32 arg4, s32 arg5) {
    s32 sp20;
    s32 sp2C;
    s32 sp30;
    M2C_UNK sp18;
    f32 sp28;
    M2C_UNK (*temp_v0_3)(M2C_UNK *);
    M2C_UNK *temp_a0_2;
    M2C_UNK *temp_s0;
    M2C_UNK *var_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    s32 *temp_a0;
    s32 *var_a0;
    s32 var_a0_2;
    u16 temp_a0_3;
    u32 temp_v0;
    u32 var_v1;
    void *temp_a1;
    void *temp_s0_2;
    void *temp_v0_2;

    if (D_8007BD60 != NULL) {
        var_v0 = NULL;
        if (arg2 != NULL) {
            if (!(func_802A6650(arg2) & 0xFF)) {
                temp_a0 = M2C_FIELD(arg2, s32 **, 8);
                if (M2C_FIELD(temp_a0, s32 *, 0x4C) != -1) {
                    func_80109318(M2C_FIELD(temp_a0, s16 *, 0x4E), arg0, 0);
                }
                goto block_5;
            }
            temp_s0 = D_8007BD60;
            temp_a0_2 = temp_s0;
            D_8007BD60 = M2C_FIELD(temp_s0, M2C_UNK **, 0);
            func_8011BA20(temp_a0_2, 0, 0x9C);
            if (arg4 != 1) {
                M2C_FIELD(temp_s0, u32 *, 0x44) = 0U;
            } else {
                temp_v0 = M2C_FIELD(arg2, u32 *, 4);
                var_v1 = 0;
                if (temp_v0 != 0) {
                    var_a0 = M2C_FIELD(arg2, s32 **, 8);
loop_10:
                    if (*var_a0 == arg5) {
                        M2C_FIELD(temp_s0, u32 *, 0x44) = var_v1;
                    } else {
                        var_v1 += 1;
                        var_a0 += 0x50;
                        if (var_v1 < temp_v0) {
                            goto loop_10;
                        }
                    }
                }
                M2C_FIELD(temp_s0, u32 *, 0x44) = 0U;
            }
            M2C_FIELD(temp_s0, u16 *, 0x4C) = (u16) D_8005EA0E;
            M2C_FIELD(temp_s0, u16 *, 0x52) = (u16) D_8005EA0E;
            if (arg0 != NULL) {
                M2C_FIELD(temp_s0, f32 *, 0x54) = (f32) M2C_FIELD(arg0, f32 *, 0);
                M2C_FIELD(temp_s0, f32 *, 0x58) = (f32) M2C_FIELD(arg0, f32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 8);
            } else {
                M2C_FIELD(temp_s0, f32 *, 0x54) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 0);
                M2C_FIELD(temp_s0, f32 *, 0x58) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x5C) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 8);
            }
            if (arg1 != NULL) {
                M2C_FIELD(temp_s0, f32 *, 0x6C) = (f32) M2C_FIELD(arg1, f32 *, 0);
                M2C_FIELD(temp_s0, f32 *, 0x70) = (f32) M2C_FIELD(arg1, f32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x74) = (f32) M2C_FIELD(arg1, f32 *, 8);
                M2C_FIELD(temp_s0, s8 *, 0x50) = arg3;
            } else {
                M2C_FIELD(temp_s0, f32 *, 0x6C) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 0);
                M2C_FIELD(temp_s0, f32 *, 0x70) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x74) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 8);
                M2C_FIELD(temp_s0, s8 *, 0x50) = arg3;
            }
            M2C_FIELD(temp_s0, M2C_UNK **, 8) = arg2;
            M2C_FIELD(temp_s0, s16 *, 0x4E) = 0;
            M2C_FIELD(temp_s0, s8 *, 0x51) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
            M2C_FIELD(temp_s0, s8 *, 0x50) = (s8) (arg3 & 0xFB);
            if (M2C_FIELD(((M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8)), u8 *, 0x32) & 1) {
                func_8025D960((s8 *) temp_s0 + 0x6C);
                temp_v0_2 = (M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8);
                temp_f0 = func_8022EC3C(M2C_FIELD(temp_v0_2, f32 *, 0x20) - M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + M2C_FIELD(((M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8)), f32 *, 0x1C);
                M2C_FIELD(temp_s0, f32 *, 0x6C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x6C) * temp_f0);
                M2C_FIELD(temp_s0, f32 *, 0x70) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x70) * temp_f0);
                M2C_FIELD(temp_s0, f32 *, 0x74) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x74) * temp_f0);
            }
            if (M2C_FIELD(((M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8)), u8 *, 0x32) & 2) {
                temp_s0_2 = &D_80075574 + 0x28;
                func_80239FCC(&D_80075574, &sp18, temp_s0_2);
                func_8023A0DC(0, 0, sp20, &sp28, temp_s0_2);
                M2C_FIELD(temp_s0, f32 *, 0x6C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x6C) + sp28);
                M2C_FIELD(temp_s0, f32 *, 0x70) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x70) + sp2C);
                M2C_FIELD(temp_s0, f32 *, 0x74) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x74) + sp30);
            }
            temp_v0_3 = M2C_FIELD(arg2, M2C_UNK (**)(M2C_UNK *), 0xC);
            if (temp_v0_3 != NULL) {
                temp_v0_3(temp_s0);
            }
            temp_f1 = *(f32 *)0x2162BC;
            temp_f0_2 = M2C_FIELD(((M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8)), f32 *, 0x10);
            if (temp_f1 <= temp_f0_2) {
                var_a0_2 = (s32) (temp_f0_2 - temp_f1) | 0x80000000;
            } else {
                var_a0_2 = (s32) temp_f0_2;
            }
            M2C_FIELD(temp_s0, s32 *, 0x3C) = var_a0_2;
            M2C_FIELD(temp_s0, f32 *, 0x24) = (f32) M2C_FIELD(((M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(arg2, s32 **, 8)), f32 *, 8);
            temp_a0_3 = M2C_FIELD(arg2, u16 *, 2);
            M2C_FIELD(temp_s0, u16 *, 0x52) = temp_a0_3;
            if ((D_800458F0 == 0) || ((s16) temp_a0_3 != 2)) {
                func_802A64B0(temp_s0, 0);
                temp_a1 = (M2C_FIELD(temp_s0, u32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 8), s32 *, 8);
                if (M2C_FIELD(temp_a1, s32 *, 0x38) != -1) {
                    M2C_FIELD(temp_s0, s32 *, 0x1C) = func_80109918(temp_s0 + 0x54, 0x7F, M2C_FIELD(temp_a1, s16 *, 0x3A));
                }
            }
            M2C_FIELD(temp_s0, M2C_UNK **, 0) = D_8007BD64;
            if (D_8007BD64 != NULL) {
                M2C_FIELD(D_8007BD64, M2C_UNK **, 4) = temp_s0;
            }
            var_v0 = temp_s0;
            M2C_FIELD(var_v0, s32 *, 4) = 0;
            D_8007BD64 = var_v0;
            /* Duplicate return node #40. Try simplifying control flow for better match */
            return var_v0;
        }
        return var_v0;
    }
block_5:
    return NULL;
}
