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

M2C_UNK func_801046A0(s32, s32, s32, s32);          /* extern */
M2C_UNK func_801048A4(s32, s32);                    /* extern */
u32 func_80104A14(s32, u32);                        /* extern */
M2C_UNK func_8010526C(s32, s32, M2C_UNK, u32);      /* extern */

u8 func_80104F44(void *arg0) {
    s32 temp_s1;
    s32 temp_v1_2;
    u32 temp_a3;
    u32 temp_v0;
    u32 temp_v0_2;
    u32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u32 *, 4);
    temp_a3 = temp_v1 >> 0xE;
    if (temp_v1 >= (u32) M2C_FIELD(arg0, u32 *, 8)) {
        return 0xFFU;
    }
    if (M2C_FIELD(arg0, u32 *, 0x24) != temp_a3) {
        temp_v1_2 = M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(arg0, u32 *, 0x24) = temp_a3;
        if (temp_v1_2 == 1) {
            func_8010526C(*M2C_FIELD(arg0, s32 **, 0x14) + (temp_a3 << 0xE) + 8, M2C_FIELD(arg0, s32 *, 0x20), 0x4000, temp_a3);
        } else if (temp_v1_2 == 0) {
            temp_s1 = *(s32 *)((temp_a3 * 4) + M2C_FIELD(arg0, s32 **, 0x14));
            temp_v0_2 = func_80104A14(temp_s1, temp_a3);
            if (temp_v0_2 != 0x524E4302) {
                if (temp_v0_2 <= 0x524E4302U) {
                    if (temp_v0_2 != 0x46494C4C) {
                        if (temp_v0_2 != 0x524E4301) {

                        } else {
                            goto block_12;
                        }
                    } else {
                        func_801048A4(temp_s1, M2C_FIELD(arg0, s32 *, 0x20));
                    }
                } else if (temp_v0_2 == 0x524E5801) {
block_12:
                    func_801046A0(temp_s1, M2C_FIELD(arg0, s32 *, 0x1C), M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0x28));
                }
            }
        }
    }
    temp_v0 = M2C_FIELD(arg0, u32 *, 4);
    M2C_FIELD(arg0, u32 *, 4) = (u32) (temp_v0 + 1);
    return *(s32 *)(M2C_FIELD(arg0, s32 *, 0x20) + (temp_v0 & 0x3FFF));
}
