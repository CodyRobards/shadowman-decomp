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

void func_8023E724(void *, s32, void *, void *);
void *func_80296BC0();
extern char D_80036B1C[];
extern char D_80036C40[];
extern char D_80036C48[];
extern char D_80036C50[];
extern char D_80036C58[];
extern char D_80075518[];
extern char D_8007BB30[];

void *func_802A52E4(u32 arg0, s32 arg1) {
    s32 *var_a2;
    f32 var_fv0;
    u8 *temp_v1;
    void *var_s0;
    void *var_v0;

    temp_v1 = arg1 + D_8007BB30;
    var_s0 = NULL;
    if (*temp_v1 != 1) {
        *temp_v1 = 1;
        switch (arg0) {
            case 1:
                var_s0 = func_80296BC0(D_80036B1C, 0, D_80036C50);
                if (var_s0 != NULL) {
                    var_fv0 = *(f32 *)0x21622C;
                    M2C_FIELD(var_s0, f32 *, 0x54) = var_fv0;
                    M2C_FIELD(var_s0, f32 *, 0x50) = var_fv0;
                }
                break;
            case 4:
                var_s0 = func_80296BC0(D_80036B1C, 0, D_80036C48);
                break;
            case 2:
                var_s0 = func_80296BC0(D_80036B1C, 0, D_80036C58);
                if (var_s0 != NULL) {
                    var_fv0 = *(f32 *)0x216228;
                    M2C_FIELD(var_s0, f32 *, 0x54) = var_fv0;
                    M2C_FIELD(var_s0, f32 *, 0x50) = var_fv0;
                }
                break;
            case 8:
                var_s0 = func_80296BC0(D_80036B1C, 0, D_80036C40);
                break;
        }
        if (var_s0 != NULL) {
            M2C_FIELD(var_s0, s8 *, 0x73) = 0;
            M2C_FIELD(var_s0, s32 *, 0x6C) = arg1;
            func_8023E724(D_80075518, arg1, D_80036B1C, var_s0);
        }
    }
    var_v0 = var_s0;
    return var_v0;
}
