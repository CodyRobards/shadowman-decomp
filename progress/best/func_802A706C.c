/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s32 func_80241504(f32 *, f32 *, s32, M2C_UNK32 *, f32); /* extern */
extern u32 D_80036E08;
extern void *D_8007AFF8;
extern u8 D_8007BBD0[];
extern void *D_8007BD38;
extern s32 D_8007BD3C;
extern M2C_UNK D_8007BD50;
extern void *D_8007BD6C;
extern M2C_UNK D_8007DB88;

void func_802A706C(s32 arg0, M2C_UNK32 *arg1) {
  void *__repair_entry_temp_v0;
    M2C_UNK32 sp18;
    M2C_UNK32 sp1C;
    M2C_UNK32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38[3];
    M2C_UNK (*temp_v1)(void *, M2C_UNK, s32);
    f32 temp_ft0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    f32 temp_t0;
    f32 temp_t1;
    f32 temp_t2;
    f32 var_fs0;
    s32 var_s1;
    void *temp_s2;
    void *temp_s2_2;
    void *temp_s3;
    void *temp_s4;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s0;

    temp_s3 = D_8007BD6C;
    temp_s2 = M2C_FIELD(arg1, M2C_UNK **, 0x6C);
    temp_s4 = M2C_FIELD(temp_s3, M2C_UNK **, 8);
    if (M2C_FIELD(temp_s3, f32 *, 0x30) != 0.0f) {
        temp_t0 = M2C_FIELD(temp_s3, f32 *, 0x54);
        temp_t1 = M2C_FIELD(temp_s3, f32 *, 0x58);
        temp_t2 = M2C_FIELD(temp_s3, f32 *, 0x5C);
        sp38[0] = temp_t0;
        sp38[1] = temp_t1;
        sp38[2] = temp_t2;
        temp_t0 = temp_t0;
        sp2C = temp_t1;
        sp30 = temp_t2;
        temp_fv1f = sp38[0] + (M2C_FIELD(temp_s3, f32 *, 0x6C) * M2C_FIELD(&D_8007DB88, f32 *, 4));
        sp38[0] = temp_fv1f;
        temp_ft0 = sp38[1] + (M2C_FIELD(temp_s3, f32 *, 0x70) * M2C_FIELD(&D_8007DB88, f32 *, 4));
        sp38[1] = temp_ft0;
        temp_fv0f = sp38[2] + (M2C_FIELD(temp_s3, f32 *, 0x74) * M2C_FIELD(&D_8007DB88, f32 *, 4));
        D_8007AFF8 = temp_s2;
        sp38[2] = temp_fv0f;
        if (temp_fv1f == temp_t0) {
            if ((temp_fv1f == sp2C) && (temp_fv0f == sp30)) {
                sp38[1] = temp_ft0 + *(f32 *)0x2162F8;
            }
        }
        if ((M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x08000000) && (func_80241504(&temp_t0, sp38, M2C_FIELD(((M2C_FIELD(temp_s3, s32 *, 0x44) * 0x50) + M2C_FIELD(temp_s4, s32 *, 8)), s32 *, 8), arg1, (f32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x64), u16 *, 0x12)) != 0)) {
            temp_s2_2 = M2C_FIELD(temp_s2, M2C_UNK **, 0x10C);
            if (temp_s2_2 == NULL) {
                M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(arg1, M2C_UNK32 *, 0x24);
                M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(arg1, M2C_UNK32 *, 0x28);
                M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(arg1, M2C_UNK32 *, 0x2C);
                temp_v1 = M2C_FIELD(temp_s4, M2C_UNK (**)(void *, M2C_UNK, s32), 0x1C);
                D_8007BD38 = NULL;
                if (temp_v1 != NULL) {
                    temp_v1(temp_s3, 1, arg0);
                }
            } else {
                D_8007BD38 = temp_s2_2;
                var_fs0 = *(f32 *)0x2162FC;
                if (M2C_FIELD(D_8007AFF8, u8 *, 0x40) == 0x38) {
                    var_fs0 = *(f32 *)0x216300;
                }
                var_s1 = 0;
                if (M2C_FIELD(temp_s2_2, s16 *, 0x3E) > 0) {
                    var_s0 = M2C_FIELD(temp_s2_2, s32 *, 0x40) + 0x2C;
loop_15:
                    sp18 = M2C_FIELD(var_s0, M2C_UNK32 *, -8);
                    sp1C = M2C_FIELD(var_s0, M2C_UNK32 *, -4);
                    sp20 = M2C_FIELD(var_s0, M2C_UNK32 *, 0);
                    D_8007BD3C = var_s1 & 0xFFFF;
                    if (func_80241504(&temp_t0, sp38, M2C_FIELD(temp_s3, s32 *, 0x24), &sp18, var_fs0) != 0) {
                        M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 0) = sp18;
                        M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 4) = sp1C;
                        M2C_FIELD(&D_8007BD50, M2C_UNK32 *, 8) = sp20;
                        if ((u32) D_80036E08 < 0xAU) {
                            __repair_entry_temp_v0 = temp_v0;
                            *(s8 *)((D_80036E08 * 0x24) + D_8007BBD0) = 2;
                            do { temp_v0 = (D_80036E08 * 0x24) + D_8007BBD0; } while (0);
                            { M2C_FIELD(temp_v0, M2C_UNK32 *, 0xC) = sp18; }
                            do { M2C_FIELD(__repair_entry_temp_v0, M2C_UNK32 *, 0x10) = sp1C; } while (0);
                            M2C_FIELD(temp_v0, M2C_UNK32 *, 0x14) = sp20;
                            temp_v0_2 = (D_80036E08 * 0x24) + D_8007BBD0;
                            M2C_FIELD(temp_v0_2, s32 *, 0x1C) = (s32)&D_8007BD3C;
                            M2C_FIELD(temp_v0_2, s32 *, 0x18) = arg0;
                            D_80036E08 += 1;
                        }
                    } else {
                        var_s1 += 1;
                        var_s0 += 0x40;
                        if ((var_s1 & 0xFFFF) >= M2C_FIELD(temp_s2_2, s16 *, 0x3E)) {

                        } else {
                            goto loop_15;
                        }
                    }
                }
            }
        }
    }
}
