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

extern float D_8007BDAC;
s32 func_80109318();
s32 func_8023DF7C();
s32 func_80268390();
s32 func_80268AF8();
extern char D_209890[];
extern s32 D_8002D420;
extern s32 D_80074BB0;
extern char D_80075518[];
extern char D_80075568[];
extern char D_8007558C[];
extern char D_8007BDA8[];

void func_802CBBA8(void) {
    s32 var_a0;
    s32 var_a2;
    s32 var_a2_2;
    f32 *var_v0;
    f32 temp_fv0f;

    var_v0 = D_8007BDA8 + 4;
    if (D_8007BDAC < *(f32 *)0x2186CC) {
        var_v0 = D_8007BDA8 + 4;
        if (M2C_FIELD(((D_80074BB0 * 0x34) + D_209890), s16 *, 8) == 0) {
            func_80268390((s32) (fabsf(D_8007BDAC + *(f32 *)0x2186D0) * *(f32 *)0x2186D4));
            func_80109318(0x112, D_8007558C, 0);
            func_80109318(-1, D_8007558C, 0);
            if (func_80268AF8(1) <= 0) {
                var_a2 = 0x4E;
            } else {
                var_a2 = 0x4D;
            }
            func_8023DF7C(D_8007558C - 0x24, D_80075518, var_a2, 0xA, 0, 2);
            return;
        }
    }
    temp_fv0f = *var_v0;
    var_a0 = -1;
    if ((temp_fv0f < *(f32 *)0x2186D8) || (var_a0 = 0xC5, (temp_fv0f < *(f32 *)0x2186DC))) {
        func_80109318(var_a0, D_8007558C, 0);
    }
    if (D_8002D420 & 1) {
        var_a2_2 = 0x1E;
    } else {
        var_a2_2 = 0x13;
    }
    func_8023DF7C(D_80075568, D_80075518, var_a2_2, 0xA, 0, 2);
    if (D_8007BDAC < *(f32 *)0x2186E0) {
        func_80109318(0x112, D_8007558C, 0);
    }
}
