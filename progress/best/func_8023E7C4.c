static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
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

M2C_UNK func_8023A154(f32, f32, void *, f32, f32 *, void *); /* extern */

void func_8023E7C4(void *arg0, void *arg1) {
    f32 sp18[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 var_f1;
    f32 var_f2;
    f32 var_f3;
    f32 var_f6;
    f32 var_f9;
    s32 temp_v1;
    s32 var_a3;
    void *temp_a2;
    void *temp_s0;
    void *var_a0;

    do { var_a0 = arg0;
    if (var_a0 != NULL) {
      f32 var_f4;
        var_a3 = 1;
        temp_a2 = M2C_FIELD(var_a0, M2C_UNK **, 0x40);
        temp_s0 = M2C_FIELD(arg1, s32 *, 0x64) + 0xC;
        temp_v1 = M2C_FIELD(var_a0, s16 *, 0x3E) - 1;
        var_f4 = M2C_FIELD(temp_a2, f32 *, 0x24);
        var_f9 = M2C_FIELD(temp_a2, f32 *, 0x28);
        var_f6 = M2C_FIELD(temp_a2, f32 *, 0x2C);
        var_f2 = var_f4;
        var_f1 = var_f9;
        var_f3 = var_f6;
        if (__repair_inline(temp_v1, 1)) {
            var_a0 = temp_a2 + 0x2C + 0x40;
            do {
                temp_f0 = M2C_FIELD(var_a0, f32 *, -8);
                if (temp_f0 < var_f4) {
                    var_f4 = temp_f0;
                }
                if (var_f2 < temp_f0) {
                    var_f2 = temp_f0;
                }
                temp_f0_2 = M2C_FIELD(var_a0, f32 *, -4);
                if (temp_f0_2 < var_f9) {
                    var_f9 = temp_f0_2;
                }
                if (var_f1 < temp_f0_2) {
                    var_f1 = temp_f0_2;
                }
                temp_f0_3 = M2C_FIELD(var_a0, f32 *, 0);
                if (temp_f0_3 < var_f6) {
                    var_f6 = temp_f0_3;
                }
                if (var_f3 < temp_f0_3) {
                    var_f3 = temp_f0_3;
                }
                /*__repair_update_run*/do { do { do { var_a3 += 1;
                var_a0 += 0x40; } while (0); } while (0); } while (0);
            } while (var_a3 < temp_v1);
        }
        temp_f0_4 = *(f32 *)0x202630;
        func_8023A154((var_f4 + ((var_f2 - var_f4) * temp_f0_4)) - M2C_FIELD(arg1, f32 *, 0x24), (var_f9 + ((var_f1 - var_f9) * temp_f0_4)) - M2C_FIELD(arg1, f32 *, 0x28), var_a0, (var_f6 + ((var_f3 - var_f6) * temp_f0_4)) - M2C_FIELD(arg1, f32 *, 0x2C), sp18, arg1 + 0x34);
        M2C_FIELD(temp_s0, s16 *, 0) = (s16) (s32) sp18[0];
        M2C_FIELD(temp_s0, s16 *, 2) = (s16) (s32) sp18[1];
        M2C_FIELD(temp_s0, s16 *, 4) = (s16) (s32) sp18[2];
    } } while (0);
}
