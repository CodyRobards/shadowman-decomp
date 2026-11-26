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

M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_80246F50(s32, M2C_UNK);                /* extern */
s32 func_8025FE34();             /* extern */
s32 func_80268AF8(M2C_UNK);                         /* extern */
M2C_UNK func_802C074C(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_802C0C1C(M2C_UNK);                     /* extern */
M2C_UNK func_802C0C58(M2C_UNK);                     /* extern */
M2C_UNK func_802C0C90(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_802C0D88(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_802C0E80(M2C_UNK);                     /* extern */
M2C_UNK func_802C0F54(M2C_UNK);                     /* extern */
s32 func_802C13A8();                                /* extern */
M2C_UNK func_802C147C(M2C_UNK);                     /* extern */
M2C_UNK func_802C15D4(M2C_UNK);                     /* extern */
M2C_UNK func_802C1730(M2C_UNK);                     /* extern */
M2C_UNK func_802C1780(M2C_UNK);                     /* extern */
extern M2C_UNK D_209890;
extern s32 D_8002D420;
extern s32 D_8002D424;
extern M2C_UNK D_8002DBD0;
extern s32 D_8002DBD4;
extern s32 D_8002DBE4;
extern s32 D_8002DBE8;
extern s32 D_80030E34;
extern s32 D_80044E84;
extern s32 D_80044E88;
extern s16 D_80044E9A;
extern s32 D_800458F0;
extern s32 D_80074BB0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern s32 D_800755F8;
extern s32 D_8007BD90;
extern u8 D_8007DB98;

void func_802C17C0(void) {
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 temp_s0;

    if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 1) {
        var_v0 = &D_800458F0;
        if (func_80268AF8(3) != 0) {
            if (func_80268AF8(4) == 0) {
                func_802C1780(0);
                func_802C1780(1);
            }
            if ((D_8002D420 & 0x200) && (D_8002DBE4 == 7)) {
                func_802C1730(1);
                var_v0_2 = (s32 *)0x80030000;
            } else {
                func_802C1780(1);
                var_v0_2 = &D_8002D420;
            }
            if ((*var_v0_2 & 0x100) && (D_8002DBD4 == 7)) {
                func_802C1730(0);
                var_v0 = (s32 *)0x80040000;
            } else {
                func_802C1780(0);
                goto block_12;
            }
        }
    } else {
block_12:
        var_v0 = &D_800458F0;
    }
    if (*var_v0 == 0) {
        if (D_8007DB98 == 0) {
            if ((M2C_FIELD(&D_8002DBD0, s32 *, 4) != 0x1D) && (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) != 0x1D)) {
                if (M2C_FIELD(&D_8002DBD0, s32 *, 4) == -1) {
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) != M2C_FIELD(&D_8002DBD0, s32 *, 4)) {
                        goto block_32;
                    }
                    if (M2C_FIELD(&D_80044E84, s32 *, 0) != M2C_FIELD(&D_8002DBD0, s32 *, 0x14)) {
                        if ((M2C_FIELD(&D_8002DBD0, s32 *, 8) == 0) && (func_8025FE34(M2C_FIELD(&D_80044E84, s32 *, 0), M2C_FIELD(&D_8002DBD0, s32 *, 0x14), &D_8002DBD0) != 0)) {
                            func_80246F50(M2C_FIELD(&D_80044E84, s32 *, 0), 0);
                            func_802C074C(M2C_FIELD(&D_80044E84, s32 *, 0), 0, 0x14);
                        }
                        M2C_FIELD(&D_80044E84, s32 *, 0) = -1;
                    }
                    if (M2C_FIELD(&D_80044E84, s32 *, 4) != -1) {
                        if ((D_8002DBE8 == 0) && (func_8025FE34(M2C_FIELD(&D_80044E84, s32 *, 4)) != 0)) {
                            func_80246F50(M2C_FIELD(&D_80044E84, s32 *, 4), 1);
                            func_802C074C(M2C_FIELD(&D_80044E84, s32 *, 4), 1, 0x14);
                        }
                        D_80044E88 = -1;
                    }
                } else {
block_32:
                    M2C_FIELD(&D_80044E84, s32 *, 4) = -1;
                    M2C_FIELD(&D_80044E84, s32 *, 0) = -1;
                }
            }
        }
        if ((D_8002D424 & 0x100) && (D_80030E34 < 3)) {
            if (D_800755F8 == 0) {
                func_802C147C(1);
            }
        }
        if ((D_8002D424 & 0x200) && (D_80030E34 < 3)) {
            if (D_800755F8 == 0) {
                func_802C15D4(1);
                goto block_43;
            }
        } else {
block_43:
            if ((D_800755F8 == 0) && !(D_8002D420 & 0x800)) {
                if (D_8002DBD4 == 6) {
                    if ((M2C_FIELD(&D_80075518, s16 *, 4) != 0x7F) && (D_8002D424 & 0x100)) {
                        func_8023DF7C(&D_80075568, &D_80075518, 0x7F, 0xA, 0x28, 2);
                        func_8023DF7C(&D_80075568, &D_80075518, -1, 0xA, 0x28, 0);
                    }
                }
                if (D_8002DBE4 == 6) {
                    if ((M2C_FIELD(&D_80075518, s16 *, 4) != 0x80) && (D_8002D424 & 0x200)) {
                        func_8023DF7C(&D_80075568, &D_80075518, 0x80, 0xA, 0x28, 2);
                        func_8023DF7C(&D_80075568, &D_80075518, -1, 0xA, 0x28, 1);
                    }
                }
                if ((D_8002DBD4 == 3) && (M2C_FIELD(&D_80075518, s16 *, 0) == -1)) {
                    if (M2C_FIELD(&D_80075518, s16 *, 4) != 0x81) {
                        func_8023DF7C(&D_80075568, &D_80075518, 0x100, 0xA, 0x28, 0);
                    }
                }
                if (D_8002DBE4 == 3) {
                    if (M2C_FIELD(&D_80075518, s16 *, 2) == -1) {
                        if (M2C_FIELD(&D_80075518, s16 *, 4) != 0x82) {
                            func_8023DF7C(&D_80075568, &D_80075518, 0x101, 0xA, 0x28, 1);
                        }
                    }
                }
            }
        }
        if (((D_80044E9A | D_8002D424) & 0x700) && (func_802C13A8() != 0)) {
            if ((u16) D_80044E9A & 0x400) {
                if ((M2C_FIELD(&D_8002DBD0, s32 *, 4) != -1) || (temp_s0 = M2C_FIELD(&D_8002DBD0, s32 *, 0x14), (temp_s0 != M2C_FIELD(&D_8002DBD0, s32 *, 4)))) {
                    func_802C0C1C(0);
                    var_v0_3 = (s32 *)0x80030000;
                } else {
                    func_802C0C58(0);
                    var_v0_3 = &D_8002D424;
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 4) == temp_s0) {
                        var_v0_3 = &D_8002D424;
                        if (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) == M2C_FIELD(&D_8002DBD0, s32 *, 4)) {
                            func_802C0C90(1, 0);
                            goto block_75;
                        }
                    }
                }
            } else {
block_75:
                var_v0_3 = &D_8002D424;
            }
            if (*var_v0_3 & 0x200) {
                if (D_8002DBE4 != -1) {
                    var_v0_4 = &D_8002D424;
                    if (D_8002D420 & 0x800) {
                        func_802C0F54(0);
                        var_v0_4 = (s32 *)0x80030000;
                    }
                } else {
                    func_802C0C90(1, 0);
                    var_v0_4 = &D_8002D424;
                    if (!(D_8002D420 & 0x800)) {
                        D_8007BD90 = 1;
                        goto block_82;
                    }
                }
            } else {
block_82:
                var_v0_4 = &D_8002D424;
            }
            if (*var_v0_4 & 0x100) {
                if (D_8002DBD4 != -1) {
                    if (D_8002D420 & 0x800) {
                        func_802C0E80(0);
                    }
                } else {
                    func_802C0D88(1, 0);
                    if (!(D_8002D420 & 0x800)) {
                        D_8007BD90 = 1;
                    }
                }
            }
        }
    }
}
