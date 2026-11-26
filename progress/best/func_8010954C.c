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

M2C_UNK func_80109318(s16, s32, M2C_UNK, s32);      /* extern */
s32 func_80113AD0(u16);                             /* extern */
extern u16 D_80052776;
extern s32 D_80074BF4;

void func_8010954C(void *arg0) {
    s16 temp_v0;
    s32 temp_ret;
    u16 temp_a0;
    void *temp_s0;

    if (D_80074BF4 & 1) {
        temp_s0 = arg0 + 8;
        temp_a0 = (u16) M2C_FIELD(temp_s0, s16 *, 4);
        if (M2C_FIELD(temp_s0, s16 *, 4) == M2C_FIELD(temp_s0, s16 *, 6)) {
            M2C_FIELD(temp_s0, s16 *, 4) = 0;
            temp_ret = func_80113AD0(temp_a0);
            if ((s32) M2C_FIELD(temp_s0, u8 *, 0xE) >= (temp_ret % 255)) {
                func_80109318(M2C_FIELD(temp_s0, s16 *, 0xC), M2C_FIELD(arg0, s32 *, 8), 0, MULT_HI(temp_ret, 0x80808081));
            }
        } else {
            temp_v0 = temp_a0 + D_80052776;
            M2C_FIELD(temp_s0, s16 *, 4) = temp_v0;
            if (M2C_FIELD(temp_s0, s16 *, 6) < temp_v0) {
                M2C_FIELD(temp_s0, s16 *, 4) = (s16) (u16) M2C_FIELD(temp_s0, s16 *, 6);
            }
        }
    }
}
