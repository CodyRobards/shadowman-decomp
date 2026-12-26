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

s32 func_80109318(s16, s32, s32); /* matched callee */
void func_80109A1C(s8 *); /* matched callee */
u32 func_80113AD0(void); /* matched callee */
void func_802397D0(f32 *); /* matched callee */
void func_8023981C(f32 *); /* matched callee */
void func_80239A3C(f32); /* matched callee */
void func_80239A94(f32); /* matched callee */
void func_8023A0DC(f32, f32, u32, void *, void *); /* matched callee */
s32 func_8026F8FC(void); /* matched callee */
void func_80270090(u8); /* matched callee */
void func_80270E0C(f32); /* matched callee */
f32 func_802712B0(f32, f32); /* matched callee */
f32 func_80272214(f32); /* matched callee */
f32 func_80272260(void); /* matched callee */
void func_80274468(void); /* matched callee */
void func_802744E8(void); /* matched callee */
void func_8027A428(void); /* matched callee */
void func_8027A7B0(s32); /* matched callee */
void func_8027AAB0(f32, f32, u32, u32); /* matched callee */
void func_8027ACC4(f32, f32, u32); /* matched callee */
f32 func_802701A4(f32, f32, M2C_UNK32, f32, f32, f32, f32); /* extern */
M2C_UNK func_80270E5C();                            /* extern */
extern f32 D_8002D390;
extern f32 D_80031C6C;
extern const s32 D_80036944;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;
extern f32 D_8007B0F0;
extern f32 D_8007B0F4;
extern s32 D_8007B0F8;

typedef struct { f32 x, y, z; } Vec80279A60;

void func_80279A60(void) {
    Vec80279A60 sp20;
    volatile f32 sp30[3];
    f32 sp40[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f11;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    u32 var_a2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f14;
    s16 var_v0;
    u16 temp_a2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u8 temp_v1;
    u8 var_a0;
    void *temp_a1;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v1_2;
    void *temp_v1_3;

    if (!(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x10000000)) {
        func_80270E5C();
        D_8007B0F8 = 0;
        if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA6) != 0) {
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA6) = (s16) ((u16) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA6) - 1);
        }
        temp_v0 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0xAA) - 1;
        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0xAA) = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            s32 random = func_80113AD0();
            f32 threshold = *(f32 *)0x2143F0;
            void *state = D_8007AFF8;
            void *player = D_8006A4FC;
            M2C_FIELD(state, u16 *, 0xAA) = random % 15 + 15;
            if (threshold < M2C_FIELD(player, f32 *, 0x18)) {
                M2C_FIELD(state, f32 *, 0xBC) = *(f32 *)0x2143F4;
            }
            player = D_8006A4FC;
            if (M2C_FIELD(player, f32 *, 0x18) < *(f32 *)0x2143F8) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)0x2143FC;
            }
        }
        if (func_8026F8FC() & 0xFF) {
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x90) == 0) {
                {
                  __typeof__(((s32) (D_8006A4FC + 0x24)) + 0) callArg = (s32) (D_8006A4FC + 0x24);
                  M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x90) = 1U;
                  func_80109318(-1, callArg, 0);
                }
            }
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) == 0x33) {
                D_8007B0F8 = 1;
                func_8023A0DC(0.0f, 0.0f, 0x433B0000U, &sp20, D_8006A4FC + 0x34);
                sp20.x += M2C_FIELD(D_8006A4FC, f32 *, 0x24);
                sp20.y += M2C_FIELD(D_8006A4FC, f32 *, 0x28) - *(f32 *)0x214400;
                sp20.z += M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
                func_80239A3C(M2C_FIELD(D_8006A4FC, f32 *, 0x1C) + *(f32 *)0x214404);
                func_80239A94(M2C_FIELD(D_8006A4FC, f32 *, 0x20) + *(f32 *)0x214408);
                func_802397D0(&D_8002D390);
                func_8023981C(&D_80031C6C);
                M2C_FIELD(&D_80031C6C, Vec80279A60 *, -0x1C) = sp20;
            }
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B) != 0) {
                D_8007B0F0 = func_80272214(*(f32 *)0x21440C);
                if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA6) < 0x33) {
                    if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA4) != 0) {
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA4) = 0;
                        func_80109318(-1, (s32) (D_8006A4FC + 0x24), 0);
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x96) = (u16) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x96) + 0x28);
                    }
                    temp_v0_2 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x96);
                    if (temp_v0_2 != 0) {
                        temp_v0_3 = temp_v0_2 - 1;
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x96) = temp_v0_3;
                        if (!(temp_v0_3 & 0xFFFF) && (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x98) == 0)) {
                            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x98) = 1U;
                        }
                        if (!(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x96) & 3)) {
                            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) == 8) {
                                func_8027ACC4(*(f32 *)0x214410, *(f32 *)0x214414, 0xC39B0000U);
                            } else {
                                func_8027ACC4(*(f32 *)0x214418, *(f32 *)0x21441C, 0xC33B0000U);
                            }
                        }
                    }
                }
                M2C_FIELD(D_8006A4FC, f32 *, 0x18) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x18) + M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xBC));
                {
                    void *state = D_8007AFF8;
                    s16 step = M2C_FIELD(state, s16 *, 0xAE);
                    u16 stepBits = M2C_FIELD(state, volatile u16 *, 0xAE);
                    if (step > 0) {
                        s16 value = M2C_FIELD(state, s16 *, 0xAC);
                        s16 limit = M2C_FIELD(state, s16 *, 0xA0);
                        u16 valueBits = M2C_FIELD(state, volatile u16 *, 0xAC);
                        u16 limitBits = M2C_FIELD(state, volatile u16 *, 0xA0);
                        if (value >= limit) {
                            M2C_FIELD(state, s16 *, 0xAC) = limitBits;
                        } else {
                            M2C_FIELD(state, s16 *, 0xAC) = valueBits + stepBits;
                        }
                    } else {
                        s16 limit = M2C_FIELD(state, s16 *, 0xA0);
                        s16 value = M2C_FIELD(state, s16 *, 0xAC);
                        u16 valueBits = M2C_FIELD(state, volatile u16 *, 0xAC);
                        u16 limitBits = M2C_FIELD(state, volatile u16 *, 0xA0);
                        s32 next = valueBits + stepBits;
                        if (-limit >= value) {
                            next = -limitBits;
                        }
                        M2C_FIELD(state, s16 *, 0xAC) = next;
                    }
                }
                if ((u32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x94) - 1) < 2U) {
                    var_f12_2 = func_80272260() + *(f32 *)0x214420;
                    if (var_f12_2 < 0.0f) {
                        var_f12_2 += *(f32 *)0x214424;
                    }
                    temp_f0 = *(f32 *)0x214428;
                    if (temp_f0 < var_f12_2) {
                        var_f12_2 -= temp_f0;
                    }
                    if ((*(f32 *)0x21442C < var_f12_2) && (var_f12_2 < *(f32 *)0x214430)) {
                        temp_f2 = *(f32 *)0x214434;
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAC) = (s16) (s32) ((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAC) * temp_f2);
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAE) = (s16) (s32) ((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAE) * temp_f2);
                    }
                    func_80270E0C((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAC));
                    goto block_46;
                }
                if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAC) != 0) {
                    sp40[0] = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70);
                    sp40[1] = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74);
                    sp40[2] = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x78);
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xD0) = *(f32 *)(f32 *)0x214438;
                    temp_f20 = (f32) fabs((f64) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xAC));
                    if (temp_f20 < func_802712B0(M2C_FIELD(D_8006A4FC, f32 *, 0x1C), (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x2C))) {
                        func_80270E0C((f32) M2C_FIELD(D_8007AFF8, s16 *, 0xAC));
                        return;
                    }
                }
                goto block_46;
            }
block_46:
            temp_v0_4 = D_8007AFF8;
            func_8027AAB0(M2C_FIELD(temp_v0_4, f32 *, 0xC8), M2C_FIELD(temp_v0_4, f32 *, 0xCC), M2C_FIELD(temp_v0_4, u32 *, 0xD0), 0x3F6E147BU);
            temp_a1 = D_8007AFF8;
            temp_v1 = M2C_FIELD(temp_a1, u8 *, 0x3B);
            switch (temp_v1) {
            case 0:
                goto case_zero;
            case 2:
                func_8027A7B0(0x14);
                return;
            case 0x14:
                        M2C_FIELD(temp_a1, s16 *, 0xA0) = 6;
                        M2C_FIELD(temp_a1, f32 *, 0xC4) = *(f32 *)(f32 *)0x21444C;
                        func_8027A428();
                        temp_v1_2 = D_8007AFF8;
                        M2C_FIELD(temp_v1_2, u16 *, 0x94) = 0U;
                        M2C_FIELD(temp_v1_2, f32 *, 0xD0) = *(f32 *)(f32 *)0x214450;
                        if (M2C_FIELD(temp_v1_2, u16 *, 0x96) != 0) {
                            M2C_FIELD(temp_v1_2, f32 *, 0xD0) = 0.0f;
                            M2C_FIELD(temp_v1_2, f32 *, 0xC8) = 0.0f;
                        }
                        temp_v0_5 = D_8007AFF8;
                        {
                            f32 x = M2C_FIELD(temp_v0_5, f32 *, 0xB0);
                            f32 y = M2C_FIELD(temp_v0_5, f32 *, 0xB4);
                            f32 z = M2C_FIELD(temp_v0_5, f32 *, 0xB8);
                            M2C_FIELD(temp_v0_5, f32 *, 0x70) = x;
                            M2C_FIELD(temp_v0_5, f32 *, 0x74) = y;
                            M2C_FIELD(temp_v0_5, f32 *, 0x78) = z;
                        }
                        temp_f0_2 = func_802701A4(M2C_FIELD(temp_v0_5, f32 *, 0xB0), M2C_FIELD(temp_v0_5, f32 *, 0xB4), M2C_FIELD(temp_v0_5, M2C_UNK32 *, 0xB8), M2C_FIELD(D_8006A4FC, f32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), M2C_FIELD(D_8006A4FC, f32 *, 0x2C), *(f32 *)0x214454);
                        temp_f9 = *(f32 *)0x214458;
                        D_8007B0F4 = temp_f0_2;
                        if (temp_f0_2 != temp_f9) {
                            temp_v0_6 = D_8007AFF8;
                            M2C_FIELD(temp_v0_6, f32 *, 0xD0) = 0.0f;
                            M2C_FIELD(temp_v0_6, f32 *, 0xC8) = 0.0f;
                            M2C_FIELD(temp_v0_6, f32 *, 0x70) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
                            M2C_FIELD(temp_v0_6, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
                            M2C_FIELD(temp_v0_6, u16 *, 0x94) = 2U;
                            M2C_FIELD(temp_v0_6, s16 *, 0xA0) = 6;
                            M2C_FIELD(temp_v0_6, f32 *, 0x78) = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                        }
                        temp_v1_3 = D_8007AFF8;
                        if ((M2C_FIELD(temp_v1_3, u16 *, 0x94) != 0) || (var_a0 = 2, (M2C_FIELD(temp_v1_3, s16 *, 0xA6) != 0))) {
                            if (M2C_FIELD(temp_v1_3, s16 *, 0xA6) == 0) {
                                if (D_8007B0F0 != temp_f9) {
                                    goto block_72;
                                }
                            } else {
block_72:
                                M2C_FIELD(temp_v1_3, u16 *, 0x94) = 1U;
                                M2C_FIELD(temp_v1_3, f32 *, 0xD0) = 0.0f;
                                M2C_FIELD(temp_v1_3, f32 *, 0x70) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
                                M2C_FIELD(temp_v1_3, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
                                M2C_FIELD(temp_v1_3, s16 *, 0xA0) = 2;
                                M2C_FIELD(temp_v1_3, f32 *, 0x78) = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                            }
                            if ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA6) == 0) && ((temp_f9_2 = *(f32 *)0x21445C, (D_8007B0F4 == temp_f9_2)) || (D_8007B0F0 == temp_f9_2))) {
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x94) = 0U;
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0xA0) = 6;
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xD0) = *(f32 *)(f32 *)0x214460;
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB0);
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB4);
                                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x78) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB8);
                            }
                            var_a0 = 2;
                        }
                        goto block_78;
            case 0xE:
                    var_a0 = 2;
                    M2C_FIELD(temp_a1, s16 *, 0x5A) = 1;
                    M2C_FIELD(temp_a1, s32 *, 0x44) = (s32) (M2C_FIELD(temp_a1, s32 *, 0x44) & ~0x2000);
                    goto block_78;
            default:
                return;
            }
case_zero:
                if (M2C_FIELD(temp_a1, u16 *, 0x9A) == 0) {
                    M2C_FIELD(temp_a1, u16 *, 0x9A) = 1U;
                    temp_f9_3 = M2C_FIELD(((M2C_FIELD(temp_a1, s16 *, 0x1A) * 0x34) + D_80036944), f32 *, 4);
                    sp30[0] = temp_f9_3;
                    temp_f0_3 = M2C_FIELD(((M2C_FIELD(temp_a1, s16 *, 0x1A) * 0x34) + D_80036944), f32 *, 8);
                    sp30[1] = temp_f0_3;
                    temp_f0_4 = M2C_FIELD(((M2C_FIELD(temp_a1, s16 *, 0x1A) * 0x34) + D_80036944), f32 *, 0xC);
                    sp30[2] = temp_f0_4;
                    temp_f2_2 = *(f32 *)0x21443C;
                    M2C_FIELD(temp_a1, f32 *, 0xC8) = (f32) ((temp_f9_3 - M2C_FIELD(D_8006A4FC, f32 *, 0x24)) * temp_f2_2);
                    M2C_FIELD(temp_a1, f32 *, 0xCC) = (f32) ((sp30[1] - M2C_FIELD(D_8006A4FC, f32 *, 0x28)) * temp_f2_2);
                    M2C_FIELD(temp_a1, f32 *, 0xD0) = (f32) ((sp30[2] - M2C_FIELD(D_8006A4FC, f32 *, 0x2C)) * temp_f2_2);
                    func_80109A1C(M2C_FIELD(temp_a1, s8 **, 0x108));
                    func_80274468();
                }
                func_80270E0C((f32) ((s32)(func_80113AD0() & 0xF) + 0xF));
                temp_f9_4 = M2C_FIELD(D_8006A4FC, f32 *, 0x18);
                if (temp_f9_4 < *(f32 *)0x214440) {
                    M2C_FIELD(D_8006A4FC, f32 *, 0x18) = (f32) (temp_f9_4 + *(f32 *)0x214444);
                }
                temp_v0_7 = D_8007AFF8;
                M2C_FIELD(D_8006A4FC, f32 *, 0x24) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x24) + M2C_FIELD(temp_v0_7, f32 *, 0xC8));
                M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(temp_v0_7, f32 *, 0xCC));
                temp_f11 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C) + M2C_FIELD(temp_v0_7, f32 *, 0xD0);
                M2C_FIELD(D_8006A4FC, f32 *, 0x2C) = temp_f11;
                temp_v0_8 = (M2C_FIELD(temp_v0_7, s16 *, 0x1A) * 0x34) + D_80036944;
                temp_f4 = M2C_FIELD(D_8006A4FC, f32 *, 0x28);
                temp_f5 = M2C_FIELD(temp_v0_8, f32 *, 8);
                if (((fabsf(M2C_FIELD(temp_v0_8, f32 *, 4) - M2C_FIELD(D_8006A4FC, f32 *, 0x24)) + fabsf(M2C_FIELD(temp_v0_8, f32 *, 0xC) - temp_f11) + fabsf(temp_f5 - temp_f4)) < *(f32 *)0x214448) || (temp_f4 < temp_f5)) {
                    func_80109318(0x52, (s32) (D_8006A4FC + 0x24), 0);
                    func_802744E8();
                    var_a0 = 1;
block_78:
                    func_80270090(var_a0);
                }

        }
    }
}







