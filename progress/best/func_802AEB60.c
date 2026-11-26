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

M2C_UNK func_8022E848(void *, void *, f32, s32, s32, s32, s32, s8 *); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
extern s32 D_8002C1B0;

void func_802AEB60(void *arg0) {
    s8 sp20;
    s8 sp21;
    s8 sp22;
    s8 sp23;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    f64 var_f4;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_s2;
    s32 var_s3;
    s8 var_v1;
    u32 *temp_s1;
    u32 var_s0;

    temp_s1 = M2C_FIELD(arg0, u32 **, 0xC);
    if (temp_s1 != NULL) {
        temp_v0 = func_80296738(0x26);
        D_8002C1B0 = temp_v0;
        if ((temp_v0 != 0) && (*temp_s1 != 0)) {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x2C);
            if (temp_f2 == 0.0f) {
                sp23 = 0;
                sp22 = 0;
                sp21 = 0;
                sp20 = 0;
            } else {
                temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / temp_f2) * *(f32 *)0x21675C;
                temp_f4 = *(f32 *)0x216760;
                if (temp_f4 <= temp_f0) {
                    var_v1 = (s32) (temp_f0 - temp_f4) | 0x80000000;
                    sp23 = var_v1;
                } else {
                    var_v1 = (s8) (s32) temp_f0;
                    sp23 = var_v1;
                }
                sp22 = var_v1;
                sp21 = var_v1;
                sp20 = var_v1;
            }
            var_s0 = 0;
            if ((*temp_s1 - 1) != 0) {
                temp_f20 = *(f32 *)0x216764;
                var_s3 = 0x14;
                var_s2 = 8;
                __repair_rows: {
                    var_a3 = 0;
                    if (var_s0 != 0) {
                        var_a3 = 3;
                        if (var_s0 != (*temp_s1 - 2)) {
                            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x34);
                            if (temp_f20 <= temp_f0_2) {
                                var_a3_2 = ((s32) (temp_f0_2 - temp_f20) | 0x80000000) + var_s0;
                            } else {
                                var_a3_2 = (s32) temp_f0_2 + var_s0;
                            }
                            var_a3 = (var_a3_2 & 1) + 1;
                        }
                    }
                    temp_v1 = 0x40 - ((u32) (var_s0 << 6) / (u32) *temp_s1);
                    var_f4 = (f64) temp_v1;
                    if (temp_v1 < 0) {
                        var_f4 += *(f64 *)0x216768;
                    }
                    func_8022E848(temp_s1 + var_s2, temp_s1 + var_s3, (f32) var_f4, var_a3, 0xFF, 0x46, 0, &sp20);
                    var_s3 += 0xC;
                    var_s0 += 1;
                    var_s2 += 0xC;
                }
if (var_s0 < (u32) (*temp_s1 - 1)) goto __repair_rows;
            }
        }
    }
}
