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

extern s32 D_8002D270;
extern s32 D_800590C0;
extern char D_8005E6C0[];

void func_80230DF8(s32 arg0) {
    char *var_a3;
    s32 var_t0;
    u16 temp_a2;
    u16 temp_v0;
    u8 *temp_v0_2;
    u8 temp_v1;
    void *var_a1;

    var_a3 = &D_8002D270;
    var_t0 = 0;
    var_a1 = D_8002D270 + 0xA;
    do {
        if ((M2C_FIELD(var_a1, u16 *, -2) & arg0) && (D_800590C0 != 0)) {
            temp_a2 = M2C_FIELD(var_a1, u16 *, 0);
            if (D_800590C0 != *(s32 *)((temp_a2 * 4) + *(s32 *)var_a3)) {
                M2C_FIELD(var_a1, u16 *, 0) = 0U;
                goto block_14;
            }
            temp_v0 = temp_a2 + 1;
            M2C_FIELD(var_a1, u16 *, 0) = temp_v0;
            if (*(s32 *)(((temp_v0 & 0xFFFF) * 4) + *(s32 *)var_a3) == 0xFFFF) {
                temp_v0_2 = var_t0 + D_8005E6C0;
                M2C_FIELD(var_a1, u16 *, 0) = 0U;
                temp_v1 = *temp_v0_2;
                if (temp_v1 == 0) {
                    *temp_v0_2 = 1;
                    goto block_14;
                }
                if (temp_v1 == 1) {
                    *temp_v0_2 = 0;
                    goto block_14;
                }
                var_t0 += 1;
            } else {
                goto block_14;
            }
        } else {
block_14:
            var_t0 += 1;
        }
        var_a1 += 0xC;
        var_a3 += 0xC;
    } while (var_t0 < 2);
}
