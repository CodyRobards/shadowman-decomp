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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O1 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80109318();
s32 func_8026E26C();
s32 func_8026E2F4();
s32 func_8029FD28();
extern u32 D_80030BCC;
extern char D_80045440[];
extern s32 D_800458F0;
extern s32 D_80074BB0[3];
extern char D_80075568[];
extern char D_80075F20[];
void func_802BDD60(void) {
    s32 *var_v0;
    s32 *var_s3;
    s32 *var_s4;
    f32 temp_ft0;
    f32 temp_fv1;
    f32 var_fv1f;
    s32 var_s1;
    u32 var_s2;
    void *var_s0;
    if (D_800458F0 != 0) return;
    var_s1 = D_80074BB0[0];
    if (var_s1 != 0x11) {
        if (var_s1 < 0x12) {
            var_s2 = 0;
            if (var_s1 != 0x10) {
                var_v0 = (s32 *)0x80070000;
            } else {
                var_s1 = 0;
                goto block_12;
            }
        } else if (var_s1 != 0x12) {
            var_s2 = 0;
            if (var_s1 != 0x13) {
                var_v0 = (s32 *)0x80070000;
            } else {
                var_s1 = 3;
                goto block_12;
            }
        } else {
            var_s1 = 2;
            goto block_12;
        }
    } else {
        var_s1 = 1;
block_12:
        var_s2 = 0;
        var_s3 = D_80075568;
        var_v0 = var_s3;
        var_s4 = D_80075F20;
    }
    var_s0 = (u8 *)D_80045440 + 4;
    __repair_rows: {
        if (M2C_FIELD(var_s0, s32 *, 0xC) == var_s1) {
            var_fv1f = M2C_FIELD(var_v0, f32 *, 0x28) - M2C_FIELD(var_s0, f32 *, 4);
            temp_ft0 = M2C_FIELD(var_v0, f32 *, 0x24) - M2C_FIELD(var_s0, f32 *, 0);
            temp_fv1 = M2C_FIELD(var_v0, f32 *, 0x2C) - M2C_FIELD(var_s0, f32 *, 8);
            if (var_s1 == 0xB) var_fv1f *= 2.0f;
            if (var_s1 == 2) var_fv1f *= *(f32 *)0x218164;
            if (((temp_ft0 * temp_ft0) + (var_fv1f * var_fv1f) + (temp_fv1 * temp_fv1)) < M2C_FIELD(var_s0, f32 *, 0x14)) {
                if (func_8026E2F4(M2C_FIELD(var_s0, s32 *, 0x10)) == 0) {
                    func_8026E26C(M2C_FIELD(var_s0, s32 *, 0x10));
                    func_8029FD28();
                    func_80109318(0xF1, (s8 *) var_v0 + 0x24, 0);
                    M2C_FIELD(var_s4, u8 *, 1) = (u8) M2C_FIELD(var_s0, u8 *, 0x1F);
                }
                D_80030BCC = var_s2;
            }
        }
        /*__repair_update_run*/do { var_s2 += 1;
        var_s0 += 0x20; } while (0);
    }
    if (var_s2 < 0xFU) goto __repair_rows;
}
