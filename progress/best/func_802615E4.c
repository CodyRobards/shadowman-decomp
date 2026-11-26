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

s32 func_80104C50();
s32 func_80104DE0();
s32 func_80104E4C();
s32 func_80104EB0();
s8 func_8023646C();
s32 func_802364D0();
s32 func_80261574();
extern void **D_8002E0A0;
extern s32 D_80030C58;
extern s32 D_8005E9D4;

void func_802615E4(s32 arg0, s32 arg1, s32 arg2) {
    s32 *var_s1;
    s32 temp_s4;
    s32 temp_v0;
    s32 var_s2;
    s32 var_s2_2;
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *var_s1_2;

    temp_s4 = D_8005E9D4 + 1;
    temp_v0 = func_80104C50();
    func_80104E4C(temp_v0, arg2, 0);
    if ((func_80104EB0(temp_v0) == 0) && (func_802364D0(temp_v0) == 0x464C4753)) {
        var_s2 = 0;
        if (temp_s4 > 0) {
            do {
                var_s1 = *(s32 *)((var_s2 * 4) + D_80030C58);
loop_5:
                var_s1 = *var_s1;
                if (var_s1 != NULL) {
                    if (M2C_FIELD(var_s1, s32 *, 0x18) == 2) {
                        temp_s0 = M2C_FIELD(var_s1, s32 **, 8);
                        M2C_FIELD(temp_s0, s8 *, 0x74) = func_8023646C(temp_v0);
                        M2C_FIELD(temp_s0, s8 *, 0x75) = func_8023646C(temp_v0);
                        M2C_FIELD(temp_s0, s8 *, 0x76) = func_8023646C(temp_v0);
                        M2C_FIELD(temp_s0, s8 *, 0x77) = func_8023646C(temp_v0);
                        if (M2C_FIELD(temp_s0, s8 *, 0x74) != -1) {
                            M2C_FIELD(temp_s0, u16 *, 0x7E) |= 0x20;
                        }
                    }
                    goto loop_5;
                }
                var_s2 += 1;
            } while (var_s2 < temp_s4);
        }
        var_s1_2 = *D_8002E0A0;
        if (var_s1_2 != NULL) {
            do {
                if (M2C_FIELD(var_s1_2, s32 *, 0x18) == 2) {
                    temp_s0_2 = M2C_FIELD(var_s1_2, s32 **, 8);
                    M2C_FIELD(temp_s0_2, s8 *, 0x74) = func_8023646C(temp_v0);
                    M2C_FIELD(temp_s0_2, s8 *, 0x75) = func_8023646C(temp_v0);
                    M2C_FIELD(temp_s0_2, s8 *, 0x76) = func_8023646C(temp_v0);
                    M2C_FIELD(temp_s0_2, s8 *, 0x77) = func_8023646C(temp_v0);
                    if (M2C_FIELD(temp_s0_2, s8 *, 0x74) != -1) {
                        M2C_FIELD(temp_s0_2, u16 *, 0x7E) |= 0x20;
                    }
                }
                var_s1_2 = M2C_FIELD(var_s1_2, s32 **, 0);
            } while (var_s1_2 != NULL);
        }
    }
    func_80104DE0(temp_v0);
    var_s2_2 = 0;
    if (temp_s4 > 0) {
        do {
            temp_a0 = *(s32 *)((var_s2_2 * 4) + D_80030C58);
            var_s2_2 += 1;
            func_80261574(temp_a0);
        } while (var_s2_2 < temp_s4);
    }
    func_80261574(D_8002E0A0);
}
