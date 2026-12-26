/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_80108AAC(s16, s32, s32); /* matched callee */
s32 func_80109318(s16, s32, s32); /* matched callee */
void func_80109A78(s32); /* matched callee */
u32 func_80113AD0(void); /* matched callee */
void func_8021FB8C(s16, s16, s16, s16, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8); /* matched callee */
f32 func_8022EBE8(f32); /* matched callee */
f32 func_8022EC3C(f32); /* matched callee */
void func_8023A0DC(f32, f32, f32, void *, void *); /* matched callee */
void func_8023DF7C(void *, void *, s32, s32, s32, s32); /* matched callee */
s32 func_80245684(void *); /* matched callee */
f32 func_8025D960(void *); /* matched callee */
int func_80268AF8(int); /* matched callee */
void func_8026E26C(s32); /* matched callee */
s32 func_8026E2F4(s32); /* matched callee */
void func_8026E4CC(s32); /* matched callee */
void * func_8029ACC8(s32, s32, s32, s32, void *, void *, f32, f32); /* matched callee */
void func_802C0C1C(s32); /* matched callee */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80293208(void *);                      /* extern */
extern s16 D_8002C110;
extern s16 D_8002C112;
extern s32 D_8002D488;
extern s32 D_8002D48C;
extern M2C_UNK D_8002D554;
extern M2C_UNK D_80036AF8;
extern M2C_UNK D_80052770;
extern u32 D_8006A9C0;
extern M2C_UNK D_8006A9C4;
extern s32 D_8006A9C8;
extern s32 D_8006A9CC;
extern s32 D_8006A9D0;
extern s32 D_800753E4;
extern void *D_80075510;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x90, 0x94], gap at: 0x88. */
s32 func_8024423C(void *arg0) {
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[3];
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_ft0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s2;
    u32 temp_v1;
    u32 temp_v1_3;
    void *temp_s2;
    void *temp_s4;
    void *temp_s5;
    void *temp_s6;
    void *temp_v0_3;

    temp_v1 = M2C_FIELD(arg0, u32 *, 8);
    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_s5 = M2C_FIELD(arg0, M2C_UNK **, 0x10);
    temp_s4 = M2C_FIELD(temp_s2, M2C_UNK **, 0x68);
    temp_s6 = M2C_FIELD(temp_s4, M2C_UNK **, 0x10);
    switch (temp_v1) {
    case 1:
        if (D_800753E4 == 0) {
            return 0;
        }
        if (M2C_FIELD(&D_80075518, u16 *, 0x1C) & 4) {
            D_8002D488 = 0;
            M2C_FIELD(arg0, u32 *, 8) = 0U;
            M2C_FIELD(D_80075510, s16 *, 0x16) = 2;
            return 0;
        }
        if (M2C_FIELD(temp_s2, s16 *, 0x7A) == 0) {
            if (func_80245684(arg0) != 0) {
                D_8006A9C8 = func_80109318(0xD6, (s32) (temp_s2 + 0x24), 1);
                D_8006A9D0 = 0;
                func_80293208(arg0);
                D_8002D488 = 1;
                func_80268E6C(4, -0x2774);
                func_802C0C1C(1);
                func_8023DF7C(&D_80075568, &D_80075518, 0x76, 0xA, 0x46, 2);
                M2C_FIELD(temp_s6, s32 *, 4) = 3;
                M2C_FIELD(arg0, s32 *, 0x38) = 0x78;
                D_8006A9C0 = 0;
                M2C_FIELD(arg0, u32 *, 8) = 2U;
                temp_v0 = M2C_FIELD(arg0, s32 *, 0x18) * 0x64;
                M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (0x78 - M2C_FIELD(temp_s6, s32 *, 4));
                M2C_FIELD(arg0, s32 *, 0x40) = temp_v0;
                D_8002D48C = temp_v0;
                D_8006A9CC = func_80109318(0xD5, (s32) (&D_80075568 + 0x24), 1);
                M2C_FIELD(&D_8006A9C4, s32 *, 0) = 0xFF;
                M2C_FIELD(D_80075510, s16 *, 0x16) = 1;
            }
        } else {
block_31:
            M2C_FIELD(arg0, u32 *, 8) = 4U;
            D_8002D488 = 0;
            M2C_FIELD(D_80075510, s16 *, 0x16) = 2;
        }
    default:
    case 0:
    case 3:
    case 4:
block_32:
        return 1;
    case 2:
        temp_v1_2 = D_8006A9D0 + M2C_FIELD(&D_80052770, s32 *, 4);
        D_8006A9D0 = temp_v1_2;
        if (temp_v1_2 > 0x4B) {
            if (M2C_FIELD(&D_8006A9C4, s32 *, 0) == 0xFF) {
                func_80293208(arg0);
                temp_a1 = M2C_FIELD(arg0, s32 *, 0x3C);
                temp_v0_2 = M2C_FIELD(arg0, s32 *, 0x38) - M2C_FIELD(&D_80052770, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 0x38) = temp_v0_2;
                if (temp_v0_2 < temp_a1) {
                    temp_v1_3 = D_8006A9C0 + 1;
                    D_8006A9C0 = temp_v1_3;
                    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (temp_a1 - M2C_FIELD(temp_s6, s32 *, 4));
                    if (temp_v1_3 >= 6U) {
                        D_8006A9C0 = 0;
                    }
                    M2C_FIELD(temp_s4, s32 *, 0) = (s32) *(s32 *)((D_8006A9C0 * 4) + &D_8002D554);
                }
                if ((M2C_FIELD(temp_s4, s32 *, 0) == 0) && ((func_80268AF8(4) >= M2C_FIELD(arg0, s32 *, 0x40)) || (temp_s0 = func_80268AF8(4), ((temp_s0 < func_80268AF8(3)) == 0)))) {
                    if (func_80268AF8(3) >= M2C_FIELD(arg0, s32 *, 0x40)) {
                        M2C_FIELD(&D_8006A9C4, s32 *, 0) = (s32) ((M2C_FIELD(&D_8006A9C4, s32 *, 0) - 1) - M2C_FIELD(&D_80052770, s32 *, 4));
                        if (func_8026E2F4(8) == 0) {
                            func_8026E26C(8);
                        }
                        func_8026E4CC((s32) temp_s2);
                        M2C_FIELD(temp_s5, s32 *, 0) = (s32) (M2C_FIELD(temp_s5, s32 *, 0) & ~0x20 & ~0x80);
                        func_80108AAC(0x70, 0x3F, 0x7FFF);
                        func_8023DF7C(&D_80075568, &D_80075518, 0x78, 0xA, 0x1E, 2);
                        M2C_FIELD(temp_s2, s16 *, 0x7A) = 1;
                        M2C_FIELD(temp_s6, s32 *, 4) = 2;
                        M2C_FIELD(temp_s4, s32 *, 0xC) = 2;
                        func_80109A78(D_8006A9C8);
                        func_80109A78(D_8006A9CC);
                        func_80109318(0xD4, (s32) (temp_s2 + 0x24), 0);
                        temp_v0_3 = M2C_FIELD(temp_s2, M2C_UNK **, 0x64);
                        func_8023A0DC((f32) M2C_FIELD(temp_v0_3, s16 *, 0xC), (f32) M2C_FIELD(temp_v0_3, s16 *, 0xE), (f32) M2C_FIELD(temp_v0_3, s16 *, 0x10), sp38, temp_s2 + 0x34);
                        temp_fv0f = sp38[0] + M2C_FIELD(temp_s2, f32 *, 0x58);
                        sp38[0] = temp_fv0f;
                        temp_fv1f = sp38[1] + M2C_FIELD(temp_s2, f32 *, 0x5C);
                        sp38[1] = temp_fv1f;
                        temp_ft0 = sp38[2] + M2C_FIELD(temp_s2, f32 *, 0x60);
                        temp_fs0f = *(f32 *)0x2028C8;
                        var_s2 = 0x19;
                        sp48[0] = M2C_FIELD(&D_80075568, f32 *, 0x24) - temp_fv0f;
                        sp38[2] = temp_ft0;
                        sp48[2] = M2C_FIELD(&D_80075568, f32 *, 0x2C) - temp_ft0;
                        sp48[1] = (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x2028C4) - temp_fv1f;
                        func_8025D960(sp48);
                        do {
                            sp58[0] = sp48[0];
                            sp58[1] = sp48[1];
                            sp58[2] = sp48[2];
                            sp58[0] += func_8022EBE8(temp_fs0f);
                            sp58[1] += func_8022EBE8(*(f32 *)0x2028CC);
                            sp58[2] += func_8022EBE8(temp_fs0f);
                            temp_s0_2 = func_80113AD0() % 3;
                            var_s2 -= 1;
                            temp_fs0 = func_8022EC3C(*(f32 *)0x2028D0) + *(f32 *)0x2028D4;
                            func_8029ACC8(6, temp_s0_2, (s32) sp38, (s32) sp58, sp48, sp58, temp_fs0, (f32) ((func_80113AD0() % 50) + 0x64));
                        } while (var_s2 >= 0);
                    } else {
                        func_8023DF7C(&D_80075568, &D_80075518, 0x77, 0xA, 0x1E, 2);
                        func_80109318(0xCE, (s32) (&D_80075568 + 0x24), 0);
                        M2C_FIELD(temp_s4, s32 *, 0xC) = 0;
                        M2C_FIELD(arg0, u32 *, 8) = 0U;
                        D_8002D488 = 0;
                        M2C_FIELD(D_80075510, s16 *, 0x16) = 2;
                        M2C_FIELD(temp_s5, s32 *, 4) = 0;
                        func_80109A78(D_8006A9C8);
                        func_80109A78(D_8006A9CC);
                    }
                    func_80268E6C(4, -0x2710);
                    return 1;
                }
                func_80268E6C(4, 0x32);
                return 1;
            }
            if (M2C_FIELD(&D_8006A9C4, s32 *, 0) != 0) {
                func_8021FB8C(0, 0, D_8002C110, D_8002C112, 2, 2, (s32) &D_80036AF8, 0, 0U, 3U, (u8) (s32) M2C_FIELD(&D_8006A9C4, u8 *, 3), (u8) (s32) M2C_FIELD(&D_8006A9C4, u8 *, 3), (u8) (s32) M2C_FIELD(&D_8006A9C4, u8 *, 3), (u8) (s32) M2C_FIELD(&D_8006A9C4, u8 *, 3));
            }
            temp_v1_4 = M2C_FIELD(&D_8006A9C4, s32 *, 0) - ((M2C_FIELD(&D_80052770, s32 *, 4) + 1) * 2);
            M2C_FIELD(&D_8006A9C4, s32 *, 0) = temp_v1_4;
            if (temp_v1_4 <= 0) {
                M2C_FIELD(arg0, u32 *, 8) = 0x3E7U;
                func_80293208(arg0);
                goto block_31;
            }
            goto block_32;
        }
        goto block_32;
    }
}
