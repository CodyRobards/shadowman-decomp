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

s32 func_8010A020();
s32 func_80113AD0();
s16 func_8023646C();
s16 func_8023648C();
extern char D_202970[];

void func_8026DC98(s32 arg0, s32 arg1, s16 *arg2) {
    u8 sp[256];
    char *var_s5;
    s16 temp_a1;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_s3;
    s16 var_s6;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s1;
    void *var_s2;

    temp_a1 = arg1 - 1;
    var_s6 = temp_a1;
    var_s5 = arg2;
    if (temp_a1 != -1) {
        var_s2 = arg2 + 4;
        do {
            *(s16 *)var_s5 = func_8023648C(arg0);
            func_8023646C(arg0);
            M2C_FIELD(var_s2, s32 *, 0) = 0;
            M2C_FIELD(var_s2, s16 *, 4) = 0;
            temp_s0 = func_8023646C(arg0);
            temp_v1 = func_80113AD0() % temp_s0;
            M2C_FIELD(var_s2, s16 *, -2) = -1;
            temp_s0_2 = temp_s0 - 1;
            var_s3 = temp_s0_2;
            var_s1 = temp_v1;
            if (temp_s0_2 != -1) {
                do {
                    if ((var_s1 << 0x10) == 0) {
                        M2C_FIELD(var_s2, s16 *, -2) = func_8023648C(arg0);
                    } else {
                        func_8023648C(arg0);
                    }
                    temp_v0_2 = var_s3 - 1;
                    var_s3 = temp_v0_2;
                    var_s1 -= 1;
                } while (temp_v0_2 != -1);
            }
            func_8010A020(M2C_FIELD(var_s2, s16 *, -2), M2C_FIELD((sp + ((func_8023646C(arg0) & 0xFF) * 4)), s32 *, 0x10));
            temp_v0_3 = func_8023646C(arg0) & 0xFF;
            if (temp_v0_3 != 0) {
                M2C_FIELD(var_s2, s32 *, 0) = (s32) *(s32 *)(((temp_v0_3 - 1) * 4) + D_202970);
            }
            var_s2 += 0xC;
            temp_v0 = var_s6 - 1;
            var_s6 = temp_v0;
            var_s5 += 0xC;
        } while (temp_v0 != -1);
    }
}
