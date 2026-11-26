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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
extern s32 D_8002D4B4;
extern f32 D_80074BC0;

void func_8025B2F0(void *arg0) {
    f32 temp_fv0;
    s32 *temp_v0;
    s32 temp_v1;
    void *temp_a1;
    void *temp_s0;

    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_a1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    temp_v0 = M2C_FIELD(temp_a1, s32 **, 0x68);
    if (temp_v1 == 1) {
        *temp_v0 = 1;
        if (M2C_FIELD(temp_a1, s16 *, 0x7A) == 3) {
            M2C_FIELD(temp_a1, s16 *, 0x7A) = 0;
            if (D_8002D4B4 == 0) {
                M2C_FIELD(temp_s0, s32 *, 0) = 2;
                M2C_FIELD(temp_s0, f32 *, 4) = *(f32 *)(f32 *)0x203A04;
            }
        }
    } else if (temp_v1 == 0) {
        *temp_v0 = 0;
        if (M2C_FIELD(temp_a1, s16 *, 0x7A) == 3) {
            M2C_FIELD(temp_a1, s16 *, 0x7A) = 0;
            if (D_8002D4B4 == 1) {
                func_80109318(-1, temp_a1 + 0x24, 0);
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
            }
        }
    } else {
        if (temp_v1 != 2) {
            return;
        }
        if (M2C_FIELD(temp_a1, s16 *, 0x7A) == 3) {
            M2C_FIELD(temp_a1, s16 *, 0x7A) = 0;
            if (D_8002D4B4 == 1) {
                M2C_FIELD(temp_s0, s32 *, 0) = (s32) D_8002D4B4;
            }
        } else {
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 4) - D_80074BC0;
            M2C_FIELD(temp_s0, f32 *, 4) = temp_fv0;
            if (temp_fv0 < 0.0f) {
                func_80109318(0x1D2, temp_a1 + 0x24, 0);
                M2C_FIELD(temp_s0, s32 *, 0) = 0;
            }
        }
    }
}
