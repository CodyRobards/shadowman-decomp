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

s32 func_80109318(); /* extern */
M2C_UNK func_80109A78(s32, s32 *, s32 *, void *);   /* extern */
M2C_UNK func_8023B094(void *, s32 *, s32 *, void *); /* extern */
M2C_UNK func_8025D79C(s32, s32 *, s32 *, void *);   /* extern */
extern M2C_UNK D_2038E4;
extern M2C_UNK D_2038FC;
extern u32 D_8002D4B4;
extern M2C_UNK D_80052770;
extern void *D_8005EA2C;
extern s32 D_80072C3C;
extern void *D_80075558;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_8007BDB8;

void func_80259AB8(void *arg0) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    M2C_UNK *temp_s0;
    M2C_UNK var_a0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s16 temp_a0;
    s16 temp_v0;
    s32 *temp_a1;
    s32 temp_a0_2;
    s32 temp_t0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    void *temp_a3;
    void *temp_s1;

    sp10 = M2C_FIELD(&D_2038E4, s32 *, 0);
    sp14 = M2C_FIELD(&D_2038E4, s32 *, 4);
    sp18 = M2C_FIELD(&D_2038E4, s32 *, 8);
    sp1C = M2C_FIELD(&D_2038E4, s32 *, 0xC);
    sp20 = M2C_FIELD(&D_2038E4, s32 *, 0x10);
    sp24 = M2C_FIELD(&D_2038E4, s32 *, 0x14);
    sp28 = M2C_FIELD(&D_2038FC, s32 *, 0);
    sp2C = M2C_FIELD(&D_2038FC, s32 *, 4);
    sp30 = M2C_FIELD(&D_2038FC, s32 *, 8);
    sp34 = M2C_FIELD(&D_2038FC, s32 *, 0xC);
    sp38 = M2C_FIELD(&D_2038FC, s32 *, 0x10);
    sp3C = M2C_FIELD(&D_2038FC, s32 *, 0x14);
    temp_s1 = M2C_FIELD(arg0, void **, 8);
    temp_a3 = M2C_FIELD(temp_s1, void **, 0x6C);
    temp_t0 = M2C_FIELD(temp_a3, s32 *, 0);
    temp_a1 = M2C_FIELD(temp_s1, s32 **, 0x68);
    switch (temp_t0) {                              /* switch 1; irregular */
    case 0x64:                                      /* switch 1 */
        M2C_FIELD(temp_a3, s32 *, 0) = (s32) M2C_FIELD(temp_a3, s32 *, 0x10);
        temp_fv0 = *(&sp10 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8)));
        M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0;
        M2C_FIELD(temp_s1, f32 *, 0x5C) = temp_fv0;
        M2C_FIELD(temp_s1, u8 *, 0x71) = (u8) M2C_FIELD((&sp28 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8))), u8 *, 3);
        temp_v1 = M2C_FIELD(temp_a3, s32 *, 0);
        switch (temp_v1) {                          /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            *temp_a1 = 4;
            break;
        case 3:                                     /* switch 2 */
            D_80072C3C = 0;
            *temp_a1 = 0;
            break;
        }
        func_8023B094(temp_s1, temp_a1, &sp10, temp_a3);
        return;
    case 0x0:                                       /* switch 1 */
        temp_v0 = M2C_FIELD(temp_s1, s16 *, 0x7A);
        M2C_FIELD(temp_a3, s32 *, 0) = 1;
        M2C_FIELD(temp_a3, s32 *, 0xC) = 0;
        M2C_FIELD(temp_a3, s32 *, 4) = (s32) temp_v0;
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        M2C_FIELD(temp_s1, f32 *, 0x28) = *(f32 *)(&sp10 + (temp_v0 * 8));
        return;
    case 0x1:                                       /* switch 1 */
        temp_a0 = M2C_FIELD(temp_s1, s16 *, 0x7A);
        if (temp_a0 == 3) {
            if (D_8002D4B4 != 2) {
                if ((u32) D_8002D4B4 < 3U) {
                    if (D_8002D4B4 != temp_t0) {
                        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                        return;
                    }
                    M2C_FIELD(temp_a3, s32 *, 0xC) = 0;
                    M2C_FIELD(temp_s1, f32 *, 0x28) = *(f32 *)(&sp10 + (M2C_FIELD(temp_a3, s32 *, 4) * 8));
                    goto block_27;
                }
                if (D_8002D4B4 != temp_a0) {
                    if (D_8002D4B4 != 4) {
                        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                        return;
                    }
                    M2C_FIELD(temp_a3, s32 *, 0xC) = 0;
                    goto block_30;
                }
                M2C_FIELD(temp_a3, s32 *, 0xC) = temp_t0;
block_30:
                M2C_FIELD(temp_a3, s32 *, 0) = 2;
                func_80109318(0x15D, &D_8007558C, 0, temp_a3);
                goto block_31;
            }
            M2C_FIELD(temp_a3, s32 *, 0xC) = temp_t0;
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD((&sp10 + (M2C_FIELD(temp_a3, s32 *, 4) * 8)), f32 *, 4);
block_27:
            M2C_FIELD(temp_s1, u8 *, 0x71) = (u8) M2C_FIELD((&sp28 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8))), u8 *, 3);
            *temp_a1 = 4;
block_31:
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
            return;
        }
        return;
    case 0x2:                                       /* switch 1 */
        temp_v0_2 = *temp_a1;
        if (temp_v0_2 > 0) {
            *temp_a1 = temp_v0_2 - 1;
            return;
        }
        temp_fv0_2 = M2C_FIELD(temp_s1, f32 *, 0x28);
        temp_fv0f = *(&sp10 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8)));
        M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f;
        temp_fv0f_2 = temp_fv0f - temp_fv0_2;
        M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + temp_fv0f_2);
        M2C_FIELD(&D_8007BDB8, s32 *, 0) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x24);
        M2C_FIELD(&D_8007BDB8, f32 *, 4) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
        M2C_FIELD(&D_8007BDB8, s32 *, 8) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x2C);
        temp_fv0_3 = M2C_FIELD(D_8005EA2C, f32 *, 0x10) + temp_fv0f_2;
        M2C_FIELD(D_8005EA2C, f32 *, 0x10) = temp_fv0_3;
        M2C_FIELD(D_8005EA2C, f32 *, 4) = temp_fv0_3;
        M2C_FIELD(D_80075558, f32 *, 0xE8) = (f32) (M2C_FIELD(D_80075558, f32 *, 0xE8) + temp_fv0f_2);
        M2C_FIELD(temp_a3, s32 *, 0) = 3;
        M2C_FIELD(temp_a3, s32 *, 8) = 0x15E;
        M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) M2C_FIELD((&sp28 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8))), u8 *, 3);
        M2C_FIELD(temp_s1, u8 *, 0x71) = (u8) M2C_FIELD((&sp28 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8))), u8 *, 3);
        temp_s0 = &D_80075568 + 0x24;
        func_8025D79C(*(&sp28 + ((M2C_FIELD(temp_a3, s32 *, 0xC) * 4) + (M2C_FIELD(temp_a3, s32 *, 4) * 8))), temp_a1, &sp10, temp_a3);
        func_80109318(0x162, temp_s0, 0);
        D_80072C3C = func_80109318(0x160, temp_s0, 1);
        return;
    case 0x3:                                       /* switch 1 */
        temp_v1_2 = M2C_FIELD(temp_a3, s32 *, 8);
        if (temp_v1_2 > 0) {
            temp_a0_2 = temp_v1_2 - M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(temp_a3, s32 *, 8) = temp_a0_2;
            if ((temp_v1_2 >= 0x15) && (temp_a0_2 < 0x15)) {
                func_80109A78(D_80072C3C, temp_a1, &sp10, temp_a3);
                var_a0 = 0x163;
block_45:
                func_80109318(var_a0, &D_8007558C, 0);
            } else if (D_80072C3C == 0) {
                D_80072C3C = func_80109318(0x160, &D_8007558C, 1, temp_a3);
                return;
            }
        } else {
            M2C_FIELD(temp_a3, s32 *, 0) = 4;
            return;
        }
        break;
    case 0x4:                                       /* switch 1 */
        temp_v1_3 = *temp_a1;
        if (temp_v1_3 < 4) {
            *temp_a1 = temp_v1_3 + 1;
            return;
        }
        var_a0 = 0x161;
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        M2C_FIELD(temp_a3, s32 *, 0) = 1;
        goto block_45;
    }
}
