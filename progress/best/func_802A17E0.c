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

s32 func_80113AD0();                                /* extern */
M2C_UNK func_8022E848(void *, void *, f32, s32, s32, s32, s32, M2C_UNK *); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
M2C_UNK func_8029B14C(void *, f32 *, M2C_UNK, M2C_UNK, s32); /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_800619F0;
extern M2C_UNK D_8007DB78;

void func_802A17E0(void *arg0) {
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_f0;
    f64 var_f4;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_a3;
    s32 var_s1;
    s32 var_s3;
    u32 temp_v0_3;
    u32 var_s2;
    u32 var_s4;
    void *temp_a0;
    void *temp_s0;
    void *temp_v0_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    sp20 = -M2C_FIELD(arg0, f32 *, 0x18);
    sp24 = -M2C_FIELD(arg0, f32 *, 0x1C);
    sp28 = -M2C_FIELD(arg0, f32 *, 0x20);
    func_8029B14C(arg0, &sp20, 0x3F4CCCCD, 0x41F00000, 2);
    if (temp_s0 != NULL) {
        temp_v0 = M2C_FIELD(temp_s0, s32 *, 4);
        M2C_FIELD(temp_s0, s32 *, 4) = (s32) (temp_v0 - 1);
        if (temp_v0 == 0) {
            M2C_FIELD(temp_s0, s32 *, 4) = 0xB;
        }
        temp_v0_2 = temp_s0 + (M2C_FIELD(temp_s0, s32 *, 4) * 0xC);
        M2C_FIELD(temp_v0_2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(temp_v0_2, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 4);
        M2C_FIELD(temp_v0_2, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 8);
        temp_v0_3 = M2C_FIELD(temp_s0, u32 *, 0) + 1;
        M2C_FIELD(temp_s0, u32 *, 0) = temp_v0_3;
        if (temp_v0_3 >= 0xDU) {
            M2C_FIELD(temp_s0, u32 *, 0) = 0xCU;
        }
        temp_v0_4 = func_80296738(0x26);
        D_8002C1B0 = temp_v0_4;
        if (temp_v0_4 != 0) {
            var_s3 = M2C_FIELD(temp_s0, s32 *, 4);
            var_s2 = 0;
            if ((M2C_FIELD(temp_s0, u32 *, 0) - 1) != 0) {
                var_s4 = 0;
                var_s1 = (var_s3 * 0xC) + 8;
                __repair_rows: {
                    var_a3 = 0;
                    if (var_s2 != 0) {
                        var_a3 = 3;
                        if (var_s2 != (M2C_FIELD(temp_s0, u32 *, 0) - 1)) {
                            var_a3 = (func_80113AD0() % 2) + 1;
                        }
                    }
                    temp_a0 = temp_s0 + var_s1;
                    var_s3 += 1;
                    var_s1 += 0xC;
                    if (var_s3 == 0xC) {
                        var_s1 = 8;
                        var_s3 = 0;
                    }
                    temp_v1 = 0x30 - (var_s4 / (u32) M2C_FIELD(temp_s0, u32 *, 0));
                    var_f4 = (f64) temp_v1;
                    if (temp_v1 < 0) {
                        var_f4 += *(f64 *)0x215F90;
                    }
                    func_8022E848(temp_a0, temp_s0 + var_s1, (f32) var_f4, var_a3, 0xFF, 0x46, 0, &D_800619F0);
                    var_s2 += 1;
                    var_s4 += 0x30;
                }
if (var_s2 < (u32) (M2C_FIELD(temp_s0, u32 *, 0) - 1)) goto __repair_rows;
            }
        }
    }
}
