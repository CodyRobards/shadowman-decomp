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

M2C_UNK func_802427E8();                            /* extern */
M2C_UNK func_802428D8();                            /* extern */
M2C_UNK func_80295904();                            /* extern */
M2C_UNK func_8029617C();                            /* extern */
M2C_UNK func_8029D5E0();                            /* extern */
M2C_UNK func_802A5A30();                            /* extern */
extern s32 D_8002D2B4;
extern M2C_UNK D_80036C00;
extern M2C_UNK D_80036C08;
extern M2C_UNK D_80036C10;
extern M2C_UNK D_80036C20;
extern M2C_UNK D_80036D40;
extern M2C_UNK D_80036D48;
extern M2C_UNK D_80036D50;
extern M2C_UNK D_80036D58;
extern s32 D_80074CF8;
extern s32 D_80075F50;
extern s32 D_8007BADC;
extern void *D_8007BAF4;
extern M2C_UNK D_8007DB78;

void func_80296D8C(void) {
    s16 temp_a0;
    s32 *var_v1;
    s32 var_a1;
    void *temp_s1;
    void *temp_v1;
    void *temp_v1_2;
    void *var_s0;

    func_8029D5E0();
    func_802428D8();
    D_8007BADC = 0;
    if (D_80075F50 & 0x800) {
        func_802A5A30();
    }
    var_s0 = D_8007BAF4;
    if (var_s0 != NULL) {
        do {
            temp_v1 = M2C_FIELD(var_s0, M2C_UNK **, 0x48);
            temp_s1 = M2C_FIELD(var_s0, M2C_UNK **, 0x3C);
            var_a1 = 1;
            if (temp_v1 != NULL) {
                temp_a0 = M2C_FIELD(var_s0, s16 *, 0x70);
                if ((temp_a0 != -1) && (temp_a0 != D_8002D2B4)) {
                    var_a1 = 0;
                    if (((temp_v1 == &D_80036C10) || (temp_v1 == &D_80036D40)) && (D_80074CF8 != -1)) {
                        var_v1 = &D_80074CF8;
loop_11:
                        var_v1 += 1;
                        if (*var_v1 != temp_a0) {
                            if (*var_v1 != -1) {
                                goto loop_11;
                            }
                        } else {
                            var_a1 = 1;
                        }
                    }
                }
                if ((var_a1 == 1) && (M2C_FIELD(&D_8007DB78, u8 *, 0x23) == 0)) {
                    if ((M2C_FIELD(&D_8007DB78, u8 *, 0x20) == var_a1) && (temp_v1_2 = M2C_FIELD(var_s0, M2C_UNK **, 0x48), (temp_v1_2 != &D_80036C00)) && (temp_v1_2 != &D_80036C08) && (temp_v1_2 != &D_80036C20) && (temp_v1_2 != &D_80036C10) && (temp_v1_2 != &D_80036D50) && (temp_v1_2 != &D_80036D48) && (temp_v1_2 != &D_80036D58)) {

                    } else {
                        M2C_FIELD(M2C_FIELD(var_s0, M2C_UNK **, 0x48), M2C_UNK (**)(void *, s32), 0)(var_s0, var_a1);
                    }
                } else if (M2C_FIELD(var_s0, f32 *, 0x50) != *(f32 *)0x2158F0) {
                    M2C_FIELD(var_s0, s32 *, 0x54) = 0;
                }
                M2C_FIELD(M2C_FIELD(var_s0, M2C_UNK **, 0x48), M2C_UNK (**)(void *), 4)(var_s0);
            }
            var_s0 = temp_s1;
        } while (var_s0 != NULL);
    }
    func_80295904();
    func_8029617C();
    func_802427E8();
}
