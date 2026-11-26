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

extern void *D_8007AFF8;

void func_8010BCF4(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
    if (M2C_FIELD(((M2C_FIELD(temp_a1, s16 *, 4) * 0x38) + M2C_FIELD(temp_a1, s32 *, 0x30)), s16 *, 0x2E) == 1) {
        if (M2C_FIELD(temp_a1, s16 *, 0x16) >= M2C_FIELD(arg0, s32 *, 0x60)) {
            M2C_FIELD(arg0, s8 *, 0x64) = 0;
        } else {
            goto block_6;
        }
    } else if (!(M2C_FIELD(temp_a1, u16 *, 0x1C) & 2)) {
        M2C_FIELD(arg0, s8 *, 0x64) = 0;
    } else {
block_6:
        M2C_FIELD(arg0, s8 *, 0x64) = 1;
    }
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), s16 *, 0x16);
}
