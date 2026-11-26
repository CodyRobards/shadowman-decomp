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

M2C_UNK func_80107D8C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
extern s32 D_8002D4A4;
extern f32 D_80074BC0;

void func_80251514(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 8);
            } else {
                temp_fv0 = M2C_FIELD(temp_s1, f32 *, 0x28) + (D_80074BC0 * *(f32 *)0x20327C);
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0;
                if (M2C_FIELD(temp_s0, f32 *, 8) <= temp_fv0) {
                    M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s0, s32 *, 4);
                    M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 8);
                    M2C_FIELD(temp_s1, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s0, s32 *, 0xC);
                    M2C_FIELD(temp_s0, s32 *, 0) = 3;
                    func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x10));
                    M2C_FIELD(temp_s0, s32 *, 0x10) = 0;
                    func_80109318(0x1B4, temp_s1 + 0x24, 0);
                }
            }
        } else {
            M2C_FIELD(temp_s0, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_s1, s32 *, 0x2C);
            temp_fv0f = M2C_FIELD(temp_s0, f32 *, 8) + ((f32) (6 - M2C_FIELD(temp_s1, s16 *, 0x7C)) * *(f32 *)0x203278);
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, f32 *, 8) = temp_fv0f;
            if (D_8002D4A4 >= M2C_FIELD(temp_s1, s16 *, 0x7C)) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                M2C_FIELD(temp_s1, f32 *, 0x5C) = temp_fv0f;
            }
        }
    } else if (D_8002D4A4 >= M2C_FIELD(temp_s1, s16 *, 0x7C)) {
        func_80107D8C(0xA, 0x36, 1, 0x7F);
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, s32 *, 0x10) = func_80109918(temp_s1 + 0x24, 0x7F, -1);
    }
}
