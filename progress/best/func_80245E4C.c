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

extern int D_8002D500;
extern int D_8002D4FC;
s32 func_80104DE0();
s32 func_8011BA20();
s16 func_8023648C();
void *func_802457D0();
s32 func_80245898();
s32 func_80245D04();
s32 func_80245DE0();
s32 func_80246168();
s32 func_8024659C();
s32 func_802749F8();
extern s32 D_8002D484;
extern char D_8002D4CC[];
extern char D_8006A9D8[];
extern s32 D_80074BB0;

void func_80245E4C(void *arg0) {
    s32 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp10;
    s32 *var_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_s1;
    s32 var_s1_2;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_s0;
    void *var_s2;

    M2C_FIELD(arg0, s32 **, 8) = NULL;
    temp_v0 = func_8024659C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0x14));
    if (temp_v0 != 0) {
        var_s1 = D_8002D484;
        temp_v1 = D_8002D484 + func_8023648C(temp_v0);
        D_8002D484 = temp_v1;
        if (var_s1 < temp_v1) {
            temp_v0_2 = var_s1 * 0x50;
            var_s0 = temp_v0_2 + D_8006A9D8;
            var_s2 = temp_v0_2 + (D_8006A9D8 + 0xC);
            do {
                func_80246168(&sp10, temp_v0);
                func_8011BA20(var_s0, 0, 0x50);
                M2C_FIELD(var_s0, s32 *, 8) = 0;
                M2C_FIELD(var_s0, s32 *, 4) = sp10;
                temp_v0_3 = func_80245898(&sp10, var_s2);
                temp_a0 = M2C_FIELD(var_s0, s32 **, 0xC);
                M2C_FIELD(var_s0, s32 *, 0) = temp_v0_3;
                if ((temp_a0 != NULL) && (temp_v0_3 == 2)) {
                    func_802749F8(M2C_FIELD(temp_a0, s32 *, 0x6C));
                }
                M2C_FIELD(var_s0, s32 **, 0x10) = func_802457D0(&sp10);
                M2C_FIELD(var_s0, s32 *, 0x14) = (s32) *(s32 *)((sp40 * 4) + D_8002D4CC);
                M2C_FIELD(var_s0, s32 *, 0x18) = sp44;
                M2C_FIELD(var_s0, s32 *, 0x1C) = sp48;
                M2C_FIELD(var_s0, s32 *, 0x20) = sp4C;
                M2C_FIELD(var_s0, s32 *, 0x24) = sp50;
                M2C_FIELD(var_s0, s32 *, 0x28) = sp54;
                M2C_FIELD(var_s0, s32 *, 0x2C) = sp58;
                M2C_FIELD(var_s0, s32 *, 0x30) = sp5C;
                M2C_FIELD(var_s0, s32 *, 0x34) = sp5C;
                if (sp40 == 0x10) {
                    temp_v0_4 = M2C_FIELD(var_s0, s32 **, 0xC);
                    if (temp_v0_4 == NULL) {

                    } else if ((M2C_FIELD(M2C_FIELD(temp_v0_4, s32 **, 0x88), s16 *, 0x14) == 0x206) && (M2C_FIELD(var_s0, s32 *, 0x30) != 0x1E)) {
                        M2C_FIELD(var_s0, s32 *, 0x30) = 0x1E;
                        M2C_FIELD(var_s0, s32 *, 0x34) = 0x1E;
                    }
                }
                if ((D_80074BB0 == 0) && (M2C_FIELD(var_s0, s32 **, 0xC) == NULL)) {
                    temp_v1_2 = M2C_FIELD(var_s0, s32 **, 0x10);
                    if (temp_v1_2 != NULL) {
                        M2C_FIELD(temp_v1_2, s32 *, 4) = 0x7F;
                        goto block_17;
                    }
                } else {
block_17:
                    temp_a0_2 = M2C_FIELD(var_s0, s32 **, 0x10);
                    if (temp_a0_2 != NULL) {
                        temp_v1_3 = M2C_FIELD(var_s0, s32 *, 0);
                        if (temp_v1_3 != 4) {
                            if (temp_v1_3 != 5) {
                                if (M2C_FIELD(var_s0, s32 **, 0xC) != NULL) {
                                    func_80245DE0(var_s0);
                                    if (M2C_FIELD(var_s0, s32 *, 0x14) == D_8002D500) {
                                        temp_v0_5 = M2C_FIELD(var_s0, s32 **, 0x10);
                                        M2C_FIELD(temp_v0_5, s32 *, 0) |= 0x40;
                                        M2C_FIELD(var_s0, s32 *, 4) |= 2;
                                    }
                                }
                            } else {
                                M2C_FIELD(M2C_FIELD(var_s0, s32 **, 0xC), s32 **, 0x14) = temp_a0_2;
                                M2C_FIELD(var_s0, s32 **, 0xC) = NULL;
                            }
                        } else {
                            M2C_FIELD(M2C_FIELD(var_s0, s32 **, 0xC), s32 **, 0x18) = temp_a0_2;
                            M2C_FIELD(var_s0, s32 **, 0xC) = NULL;
                        }
                    }
                }
                var_s0 += 0x50;
                var_s1 += 1;
                var_s2 += 0x50;
            } while (var_s1 < D_8002D484);
        }
        func_80104DE0(temp_v0);
        var_s1_2 = 0;
        if (D_8002D484 > 0) {
            var_s0_2 = D_8006A9D8;
            do {
                if (M2C_FIELD(var_s0_2, s32 *, 0x14) == D_8002D4FC) {
                    func_80245D04(M2C_FIELD(var_s0_2, s32 **, 0x10) + 0x10);
                    if (M2C_FIELD(var_s0_2, s32 *, 0xC) == 0) {
                        M2C_FIELD(M2C_FIELD(var_s0_2, s32 **, 0x10), s32 *, 4) = 0x7F;
                    }
                    temp_v1_4 = M2C_FIELD(var_s0_2, s32 **, 0x10);
                    M2C_FIELD(temp_v1_4, s32 *, 0) |= 0x10;
                }
                var_s1_2 += 1;
                var_s0_2 += 0x50;
            } while (var_s1_2 < D_8002D484);
        }
        M2C_FIELD(arg0, s32 **, 8) = D_8006A9D8;
    }
}
