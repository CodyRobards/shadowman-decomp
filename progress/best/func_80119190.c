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

s32 func_8011CA50(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
s32 func_8011D040(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
s32 func_8011D5C0(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
u64 func_8011DB50(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK memcpy(u8 *, s32, s32);                     /* extern */
extern M2C_UNK D_80028670;
extern M2C_UNK D_80028684;

void func_80119190(S_func_80118D24_arg0 *arg0, u8 arg1) {
    u8 sp[256];
    char sp10[0x18];
    s32 sp28[4];
    M2C_UNK *var_s7;
    M2C_UNK var_s6;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;

    var_s7 = &D_80028670;
    temp_v1 = arg1 & 0xFF;
    if (temp_v1 == 0x58) {
        var_s7 = &D_80028684;
    }
    if (temp_v1 != 0x6F) {
        var_s6 = 0x10;
        if (temp_v1 != 0x78) {
            if (temp_v1 != 0x58) {
                var_s6 = 0xA;
                goto block_9;
            }
            var_s4 = 0x18;
        } else {
            goto block_9;
        }
    } else {
        var_s6 = 8;
block_9:
        var_s4 = 0x18;
    }
    temp_ret_2 = arg0->unk_00;
    var_s3 = arg0->unk_04;
    do { temp_a1 = arg1 & 0xFF; } while (0);
    if ((temp_a1 == 0x64) || (var_v0 = var_s3 | temp_ret_2, (temp_a1 == 0x69))) {
        var_v0 = var_s3 | temp_ret_2;
        if (arg0->unk_00 < 0) {
            var_s3 = -var_s3;
            temp_ret_2 = -temp_ret_2 - (var_s3 != 0);
            var_v0 = var_s3 | temp_ret_2;
        }
    }
    if ((var_v0 != 0) || (arg0->unk_24 != 0)) {
        var_s4 = 0x17;
        M2C_FIELD(sp10, u8 *, 0x17) = (u8) *(var_s7 + (u32) func_8011DB50(temp_ret_2, var_s3, 0, var_s6));
    }
    temp_ret = func_8011D5C0(temp_ret_2, var_s3, 0, var_s6);
    arg0->unk_00 = temp_ret;
    arg0->unk_04 = (s32) (u32) (u64) temp_ret;
    for (;;) {
        temp_v0 = arg0->unk_00;
        if ((temp_v0 > 0) || ((temp_v0 == 0) && (arg0->unk_04 != 0))) {
            if (var_s4 <= 0) {

            } else {
                temp_s2 = arg0->unk_00;
                temp_s3 = arg0->unk_04;
                temp_ret_2 = func_8011CA50(temp_s2, temp_s3, 0, var_s6);
                sp28[0] = temp_ret_2;
                sp28[1] = (u32) (u64) temp_ret_2;
                temp_ret_3 = func_8011D040(temp_s2, temp_s3, 0, var_s6);
                sp28[2] = temp_ret_3;
                sp28[3] = (u32) (u64) temp_ret_3;
                arg0->unk_00 = sp28[0];
                arg0->unk_04 = (s32) sp28[1];
                var_s4 -= 1;
                M2C_FIELD((sp + var_s4), u8 *, 0x10) = (u8) *(var_s7 + sp28[3]);
                continue;
            }
        }
        break;
    }
    temp_a2 = 0x18 - var_s4;
    arg0->unk_14 = temp_a2;
    memcpy(arg0->unk_08, sp10 + var_s4, temp_a2);
    temp_a0 = arg0->unk_14;
    temp_v1_2 = arg0->unk_24;
    if (temp_a0 < temp_v1_2) {
        arg0->unk_10 = temp_v1_2 - temp_a0;
    }
    if ((arg0->unk_24 < 0) && ((arg0->unk_30 & 0x14) == 0x10)) {
        temp_a0_2 = arg0->unk_10;
        temp_s4 = ((arg0->unk_28 - arg0->unk_0C) - temp_a0_2) - arg0->unk_14;
        if (temp_s4 > 0) {
            arg0->unk_10 = temp_a0_2 + temp_s4;
        }
    }
}
