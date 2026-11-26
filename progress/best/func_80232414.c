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

extern float D_8005E9B0;
extern float D_8005E9B4;
extern float D_8005E9B8;
s32 func_80225E2C();
s32 func_80232664();
s32 func_802327B4();
s32 func_80232D34();
extern s32 D_8002D2B0;
extern s32 D_8005E9BC;
extern void *D_8005E9F0;

void func_80232414(s16 arg0, s32 arg1) {
    s16 temp_a2;
    s16 var_a0_2;
    s16 var_a0_3;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_s0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    if (arg0 < 0) {
        temp_a2 = ~arg0;
        if (D_8002D2B0 == 0) {
            var_a0 = 1;
        } else {
            var_a0 = *(s32 *)(D_8002D2B0 + (temp_a2 >> 3)) & (1 << (temp_a2 & 7));
        }
        if (var_a0 != 0) {
            temp_s0 = M2C_FIELD(D_8005E9F0, s32 *, 8) + (temp_a2 * 0x28);
            temp_s2 = temp_s0 + 0xC;
            temp_v0 = func_802327B4(temp_s2, temp_a2);
            if (temp_v0 != -1) {
                func_80232D34(temp_s2);
                if (temp_v0 != 0) {
                    func_80225E2C(temp_s0, 1);
                    return;
                }
                func_80225E2C(temp_s0, 0);
            }
        }
    } else {
        temp_s0_2 = M2C_FIELD(D_8005E9F0, s32 *, 4) + (arg0 * 0x22);
        temp_v0_2 = func_802327B4(temp_s0_2 + 0xE, arg0);
        if (temp_v0_2 != -1) {
            if (temp_v0_2 != 0) {
                temp_v0_3 = (M2C_FIELD(temp_s0_2, s16 *, 0) * 0x10) + D_8005E9BC;
                var_v0 = 1;
                if (((M2C_FIELD(temp_v0_3, f32 *, 0) * D_8005E9B0) + (M2C_FIELD(temp_v0_3, f32 *, 4) * D_8005E9B4) + (M2C_FIELD(temp_v0_3, f32 *, 8) * D_8005E9B8) + M2C_FIELD(temp_v0_3, f32 *, 0xC)) < 0.0f) {
                    var_v0 = 0;
                }
                if (var_v0 != 0) {
                    func_80232414(M2C_FIELD(temp_s0_2, s16 *, 4), temp_v0_2);
                    var_a0_2 = M2C_FIELD(temp_s0_2, s16 *, 2);
                } else {
                    func_80232414(M2C_FIELD(temp_s0_2, s16 *, 2), temp_v0_2);
                    var_a0_2 = M2C_FIELD(temp_s0_2, s16 *, 4);
                }
                func_80232414(var_a0_2, temp_v0_2);
                return;
            }
            temp_v0_4 = (M2C_FIELD(temp_s0_2, s16 *, 0) * 0x10) + D_8005E9BC;
            var_v0_2 = 1;
            if (((M2C_FIELD(temp_v0_4, f32 *, 0) * D_8005E9B0) + (M2C_FIELD(temp_v0_4, f32 *, 4) * D_8005E9B4) + (M2C_FIELD(temp_v0_4, f32 *, 8) * D_8005E9B8) + M2C_FIELD(temp_v0_4, f32 *, 0xC)) < 0.0f) {
                var_v0_2 = 0;
            }
            if (var_v0_2 != 0) {
                func_80232664(M2C_FIELD(temp_s0_2, s16 *, 4));
                var_a0_3 = M2C_FIELD(temp_s0_2, s16 *, 2);
            } else {
                func_80232664(M2C_FIELD(temp_s0_2, s16 *, 2));
                var_a0_3 = M2C_FIELD(temp_s0_2, s16 *, 4);
            }
            func_80232664(var_a0_3);
        }
    }
}
