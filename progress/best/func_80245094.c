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

M2C_UNK func_80245614(void *);                      /* extern */
s32 func_80245684(void *);                          /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
extern s32 D_80074BB0;

s32 func_80245094(void *arg0) {
    s32 temp_s0;
    void *temp_s1;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_s0 != 1) {
        if ((temp_s0 != 0) && (temp_s0 != 2)) {
            if (temp_s0 != 3) {

            } else {
                func_80245614(arg0);
            }
        }
    } else if (func_80245684(arg0) != 0) {
        temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
        M2C_FIELD(temp_s1, s16 *, 0x7A) = (s16) temp_s0;
        if ((D_80074BB0 == 6) && (M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x88), s16 *, 0x14) == 0xE7)) {
            func_8026E4CC(temp_s1, 1);
        }
        temp_v0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x88);
        if (temp_v0 == NULL) {
            goto block_16;
        }
        if (M2C_FIELD(temp_v0, s32 *, 0x18) == 0x20000) {
            if (M2C_FIELD(temp_s1, f32 *, 0x14) == *(f32 *)0x202928) {
                M2C_FIELD(arg0, s32 *, 8) = 4;
            } else {
                M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x10), s32 *, 4) = 0;
                M2C_FIELD(arg0, s32 *, 8) = 0;
            }
        } else {
block_16:
            M2C_FIELD(arg0, s32 *, 8) = 3;
        }
    }
    return 1;
}
