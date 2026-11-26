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

extern short D_80075544;
s32 func_8023DF7C();
s32 func_8026467C();
s32 func_80268AF8();
s32 func_80268E6C();
s32 func_8026B618();
s32 func_802CD7F0();
extern s32 D_8002D420;
extern u16 D_80044E98;
extern s32 D_800458CC;
extern char D_80075518[];
extern char D_80075568[];
extern u8 D_8007DBC1;

void func_802CDB6C(void) {
    s32 *var_v0_2;
    s32 *var_v0;

    if (D_80044E98 & 0x200) {
        if (!(D_8002D420 & 0x200)) {
            if ((s32) ((*(f32 *)0x218818 - ((f32) func_80268AF8(3) * *(f32 *)0x218814)) + *(f32 *)0x21881C) < D_80075544) {
                func_8023DF7C(D_80075568, D_80075518, 0xCE, 0xA, 0, 1);
                func_8026467C();
                var_v0 = (s32 *)0x80030000;
            } else {
                func_80268E6C(4, -0x2710);
                goto block_5;
            }
            goto block_6;
        }
        goto block_7;
    }
block_5:
    var_v0 = &D_8002D420;
block_6:
    if (*var_v0 & 0x200) {
block_7:
        func_802CD7F0(1);
        var_v0_2 = D_80075518;
        if (func_80268AF8(4) >= 0x3E9) {
            func_8023DF7C(D_80075568, D_80075518, 0xD1, 0xA, 0x50, 1);
            var_v0_2 = (s32 *)0x80070000;
        }
    } else {
        if (D_8007DBC1 != 2) {
            func_8026B618(1, 0);
        }
        var_v0_2 = D_80075518;
    }
    if ((D_800458CC < M2C_FIELD(var_v0_2, s16 *, 0x2C)) && !(D_8002D420 & 0x200)) {
        func_8023DF7C(D_80075568, var_v0_2, 0xC8, 0xA, 0x96, 1);
    }
}
