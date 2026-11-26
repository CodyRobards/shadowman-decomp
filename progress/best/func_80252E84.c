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

M2C_UNK func_80295DBC(void *, void *, s16, M2C_UNK); /* extern */
extern f32 D_80074BC0;
extern M2C_UNK D_80075568;

void func_80252E84(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s16 temp_a2;
    u32 temp_v1;
    void *temp_a0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_a2 = M2C_FIELD(temp_a1, s16 *, 0x7A);
    temp_a0 = M2C_FIELD(temp_a1, M2C_UNK **, 0x6C);
    switch (temp_a2) {                              /* switch 1; irregular */
        if (M2C_FIELD(temp_a0, u32 *, 0) == 0) {
            M2C_FIELD(temp_a0, s32 *, 4) = (s32) M2C_FIELD(temp_a1, s32 *, 0x24);
            M2C_FIELD(temp_a0, f32 *, 8) = (f32) M2C_FIELD(temp_a1, f32 *, 0x28);
            M2C_FIELD(temp_a0, s32 *, 0xC) = (s32) M2C_FIELD(temp_a1, s32 *, 0x2C);
            M2C_FIELD(temp_a0, u32 *, 0) = 1U;
            M2C_FIELD(temp_a0, f32 *, 0x10) = (f32) M2C_FIELD(temp_a1, f32 *, 0x28);
            return;
        }
        return;
        temp_v1 = M2C_FIELD(temp_a0, u32 *, 0);
        switch (temp_v1) {                          /* switch 2; irregular */
            if (temp_v1 != temp_a2) {
                return;
            }
            temp_fv0 = M2C_FIELD(temp_a0, f32 *, 8) + *(f32 *)0x203344;
            M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0;
            if (M2C_FIELD(temp_a1, f32 *, 0x28) != temp_fv0) {
                M2C_FIELD(temp_a0, u32 *, 0) = 2U;
                return;
            }
            return;
            temp_fv0f = D_80074BC0 * *(f32 *)0x203348;
            M2C_FIELD(temp_a1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_a1, f32 *, 0x28) + temp_fv0f);
            M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + temp_fv0f);
            temp_fv0f_2 = M2C_FIELD(temp_a0, f32 *, 0x10);
            if (temp_fv0f_2 < M2C_FIELD(temp_a1, f32 *, 0x28)) {
                M2C_FIELD(temp_a1, f32 *, 0x28) = temp_fv0f_2;
                M2C_FIELD(temp_a0, u32 *, 0) = 5U;
                M2C_FIELD(temp_a0, f32 *, 0x10) = *(f32 *)(f32 *)0x20334C;
                return;
            }
            break;
            temp_fv0_2 = M2C_FIELD(temp_a0, f32 *, 0x10) - D_80074BC0;
            M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0_2;
            if (temp_fv0_2 < 0.0f) {
                M2C_FIELD(temp_a0, u32 *, 0) = (u32) temp_a2;
                func_80295DBC(temp_a0, temp_a1, temp_a2, 2);
                return;
            }
            break;
        }
        break;
        temp_fv0_3 = M2C_FIELD(temp_a0, f32 *, 8) + *(f32 *)0x203350;
        M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0_3;
        M2C_FIELD(temp_a1, f32 *, 0x28) = temp_fv0_3;
        M2C_FIELD(temp_a0, u32 *, 0) = 3U;
        break;
    }
}
