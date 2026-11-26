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

M2C_UNK func_8022953C();                            /* extern */
M2C_UNK func_8022954C(void *);                      /* extern */
M2C_UNK func_80229608(void *, s32);                 /* extern */

void func_8022961C(void *arg0, void *arg1) {
    M2C_UNK (*temp_a1)(void *, M2C_UNK);
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg1, u16 *, 0x1E);
    if (temp_v1 & 2) {
        func_8022953C();
    } else if (temp_v1 & 4) {
        func_8022954C(arg0);
    } else if (temp_v1 & 8) {
        func_80229608(arg0, M2C_FIELD(arg1, s32 *, 0x30));
        if (M2C_FIELD(arg1, u16 *, 0x1E) & 0x200) {
            M2C_FIELD(arg0, u16 *, 0x36) = (u16) (M2C_FIELD(arg0, u16 *, 0x36) | 0x200);
        }
    }
    temp_a1 = M2C_FIELD(arg1, M2C_UNK (**)(void *, M2C_UNK), 0x2C);
    if (temp_a1 != NULL) {
        temp_a1(arg0, temp_a1);
    }
}
