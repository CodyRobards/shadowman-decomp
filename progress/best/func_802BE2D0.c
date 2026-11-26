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

extern short D_80044EC6;
extern int D_80044EB0;
extern int D_80030E54;
extern unsigned char D_8007DB7F;
s32 func_80267F78(f32, s32, s32 *, s32, s32); /* extern */
s32 func_802A52E4();
extern char D_80030E40[];
extern char D_8004DF50[];
extern char D_8007558C[];
extern char D_8007DB78[];

void func_802BE2D0(void) {
    s32 *var_a0;
    s32 var_a1;
    void *temp_v0;
    void *temp_v1;

    var_a1 = 0;
    var_a0 = &D_80044EB0;
loop_1:
    if (D_80044EC6 == 0) {
        var_a1 += 1;
        goto block_22;
    }
    if (D_80044EB0 == 0) {
        var_a1 += 1;
        goto block_22;
    }
    if ((M2C_FIELD(var_a0, s32 *, 0x1C) != -1) && (temp_v1 = M2C_FIELD(var_a0, s32 **, 0x24), (temp_v1 != NULL))) {
        temp_v0 = M2C_FIELD(var_a0, s32 **, 0x20);
        if (temp_v0 == NULL) {
            var_a1 += 1;
            goto block_22;
        }
        if (M2C_FIELD(temp_v0, s32 *, 0x88) != 0) {
            var_a1 += 1;
            goto block_22;
        }
        if (*(M2C_FIELD(temp_v1, u8 *, 2) + D_8004DF50) != 0xA) {
            var_a1 += 1;
block_22:
            var_a0 += 0xC;
            if (var_a1 >= 5) {

            } else {
                goto loop_1;
            }
        } else {
            if (D_80030E54 & 2) {
                func_802A52E4(2, 0x10, &D_80044EB0, D_80030E40);
                func_802A52E4(2, 0x14);
                return;
            }
            if (D_8007DB7F == 0) {
                func_80267F78(*(f32 *)0x218174, 2, D_8007558C, 9, 0x16);
            }
        }
    }
}
