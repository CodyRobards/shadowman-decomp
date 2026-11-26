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
s32 func_8023204C(M2C_UNK32, f32, s32);             /* extern */
M2C_UNK func_8025BF10(void *);                      /* extern */
M2C_UNK func_80266D74(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_24AB48;
extern M2C_UNK D_80052770;
extern f32 D_8005E9E0;
extern s32 D_8007338C;
extern f32 D_80074BC0;

void func_8024E1F8(void *arg0) {
    f32 temp_fa1;
    f32 temp_fv0;
    s32 temp_v0;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 == 0) {
        M2C_FIELD(temp_s1, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24);
        M2C_FIELD(temp_s1, f32 *, 8) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
        M2C_FIELD(temp_s1, s32 *, 0xC) = (s32) M2C_FIELD(temp_s0, s32 *, 0x2C);
        return;
    }
    temp_v0 = temp_v1 + M2C_FIELD(&D_80052770, s32 *, 4);
    M2C_FIELD(temp_s1, s32 *, 0) = temp_v0;
    if (temp_v0 >= 6) {
        if ((u32) (M2C_FIELD(arg0, u16 *, 0x14) - 0x3A) < 2U) {
            D_8007338C = 0x39;
            func_80266D74(2, &D_24AB48);
        }
        temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x10) - D_80074BC0;
        temp_fa1 = M2C_FIELD(temp_s0, f32 *, 0x28) + temp_fv0;
        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0;
        M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fa1;
        if ((func_8023204C(M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24), temp_fa1, M2C_FIELD(temp_s0, s32 *, 0x2C)) != 0) && (M2C_FIELD(temp_s0, f32 *, 0x28) < D_8005E9E0)) {
            M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24) = (M2C_UNK32) M2C_FIELD(temp_s1, M2C_UNK32 *, 4);
            M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1, f32 *, 8);
            M2C_FIELD(temp_s0, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
            func_8026E4CC(temp_s0, 0);
            func_80109318(0x151, temp_s0 + 0x24, 0);
            func_8025BF10(arg0);
        }
    }
    if (M2C_FIELD(temp_s1, s32 *, 0) >= 0x12D) {
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24) = (M2C_UNK32) M2C_FIELD(temp_s1, M2C_UNK32 *, 4);
        M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1, f32 *, 8);
        M2C_FIELD(temp_s0, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
        func_8026E4CC(temp_s0, 0);
        func_8025BF10(arg0);
    }
}
