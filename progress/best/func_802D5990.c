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

s32 func_80226F54();
s32 func_80226FB0();
s32 func_8022702C();
s32 func_802D2130();
extern char D_21B198[];
extern char D_80045930[];
extern char D_80045C80[];
extern char D_8007D100[];

void func_802D5990(s32 arg0) {
    s32 temp_s2;
    s32 temp_v0_2;
    s32 var_a0_3;
    u8 *var_a0;
    char *var_s0;
    u8 temp_s1;
    u8 temp_v0;
    u8 var_a0_2;
    void *temp_v1;

    var_s0 = M2C_FIELD(((arg0 * 8) + D_80045C80), u8 **, 4);
    if ((var_s0 != NULL) && (*(u8 *)var_s0 != 0x3C)) {
        var_a0 = var_s0;
        do {
            temp_s1 = M2C_FIELD(var_s0, u8 *, 7);
            temp_s2 = ((M2C_FIELD(var_s0, u8 *, 5) - 0x30) * 0xA) - 0x30 + M2C_FIELD(var_s0, u8 *, 6);
            func_8022702C(var_a0, D_21B198, (temp_s2 * 0x18) + D_8007D100);
loop_4:
            if (func_80226F54(*(u8 *)var_s0) == 0) {
                var_s0 += 1;
                goto loop_4;
            }
loop_6:
            if (func_80226F54(*(u8 *)var_s0) != 0) {
                temp_v0 = *(u8 *)var_s0;
                if ((temp_v0 != 0xD) && (temp_v0 != 0)) {
                    var_s0 += 1;
                    goto loop_6;
                }
            }
            temp_v0_2 = func_802D2130(func_80226FB0(temp_s1 & 0xFF) & 0xFF);
            temp_v1 = (temp_s2 * 0x18) + D_8007D100;
            M2C_FIELD(temp_v1, u8 **, 0x10) = var_s0;
            M2C_FIELD(temp_v1, s32 *, 0x14) = 0;
            var_a0_2 = *(u8 *)var_s0;
            if (var_a0_2 != 0xD) {
loop_12:
                var_a0_3 = temp_s2 * 2;
                if (var_a0_2 != 0) {
                    var_s0 += 1;
                    M2C_FIELD(temp_v1, s32 *, 0x14) += 1;
                    var_a0_2 = *(u8 *)var_s0;
                    if (var_a0_2 == 0xD) {
                        goto block_14;
                    }
                    goto loop_12;
                }
            } else {
block_14:
                var_a0_3 = temp_s2 * 2;
            }
            M2C_FIELD((((var_a0_3 + temp_s2) * 8) + D_8007D100), s32 **, 0xC) = (void *) (((temp_v0_2 & 0xFF) * 0x14) + D_80045930);
loop_16:
            if (func_80226F54(*(u8 *)var_s0) != 0) {
                var_s0 += 1;
                goto loop_16;
            }
            var_a0 = var_s0;
        } while (*(u8 *)var_s0 != 0x3C);
    }
}
