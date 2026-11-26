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

extern unsigned char D_8005EA0F;
extern int D_8005EA0C;
f32 *func_801043F8();
s32 func_80104E4C();
s32 func_80109870();
s32 func_80109918();
s32 func_80113AD0();
s32 func_8023646C();
s16 func_8023648C();
s16 func_802364D0();
extern s32 D_8004DF44;
extern s32 D_8005E9FC;

void func_80109DBC(void) {
    u8 sp10;
    char *var_s5;
    char *var_s6;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_s3;
    s16 temp_v0;
    s16 var_fp;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s1;
    s32 temp_s7;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;

    if (D_8004DF44 != -1) {
        func_80104E4C(D_8005E9FC, D_8004DF44, 0);
        temp_s0 = func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        sp10 = D_8005EA0F;
        temp_s0_2 = temp_s0 - 1;
        var_fp = temp_s0_2;
        var_s5 = func_801043F8(temp_s0 * 0xC, 2, 0);
        if (temp_s0_2 != -1) {
            var_s6 = var_s5 + 8;
            do {
                D_8005EA0C = func_8023646C(D_8005E9FC);
                *(f32 *)var_s5 = (f32) func_802364D0(D_8005E9FC);
                M2C_FIELD(var_s6, f32 *, -4) = (f32) func_802364D0(D_8005E9FC);
                M2C_FIELD(var_s6, f32 *, 0) = (f32) func_802364D0(D_8005E9FC);
                temp_v0_2 = func_8023646C(D_8005E9FC);
                if (temp_v0_2 != 0) {
                    if (temp_v0_2 != 1) {
                        var_s6 += 0xC;
                    } else {
                        temp_s0_3 = func_8023646C(D_8005E9FC);
                        temp_s1 = temp_s0_3;
                        temp_s3 = func_8023648C(D_8005E9FC);
                        temp_s7 = func_8023646C(D_8005E9FC);
                        temp_s0_4 = temp_s0_3 - 1;
                        var_s1 = temp_s0_4;
                        temp_v1 = func_80113AD0() % (s32) (temp_s1 & 0xFF);
                        if ((temp_s0_4 & 0xFF) != 0xFF) {
                            var_v0 = var_s1 & 0xFF;
                            do {
                                if (var_v0 == (temp_v1 & 0xFF)) {
                                    func_80109870(var_s5, func_8023648C(D_8005E9FC), temp_s3, temp_s7 & 0xFF);
                                    var_v0_2 = var_s1 - 1;
                                } else {
                                    func_8023648C(D_8005E9FC);
                                    var_v0_2 = var_s1 - 1;
                                }
                                var_s1 = var_v0_2;
                                var_v0 = var_s1 & 0xFF;
                            } while ((var_v0_2 & 0xFF) != 0xFF);
                        }
                        var_s6 += 0xC;
                    }
                    var_s5 += 0xC;
                } else {
                    var_s6 += 0xC;
                    func_80109918(var_s5, 0x7F, func_8023648C(D_8005E9FC));
                    var_s5 += 0xC;
                }
                temp_v0 = var_fp - 1;
                var_fp = temp_v0;
            } while (temp_v0 != -1);
        }
        D_8005EA0C = (s32) sp10;
    }
}
