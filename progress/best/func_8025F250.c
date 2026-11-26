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
M2C_UNK func_80246F50();       /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8026B618(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_802C074C(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
extern M2C_UNK D_25D6EC;
extern M2C_UNK D_25EB34;
extern M2C_UNK D_25FB40;
extern s8 D_8002C1BC;
extern s32 D_8002D424;
extern M2C_UNK D_8002DBD0;
extern M2C_UNK D_800309F0;
extern s32 D_80030C74;
extern s32 D_80031114;
extern M2C_UNK D_80044E84;
extern s16 D_80044E9A;
extern M2C_UNK *D_80052778;
extern u8 D_80074C37;
extern u8 D_80074C38;
extern u8 D_80074C39;
extern M2C_UNK *D_80074C44;
extern s32 D_800752D0;
extern s32 D_800753E4;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern s8 D_80075F22;
extern M2C_UNK D_8007DB78;

void func_8025F250(void) {
    M2C_UNK **var_v1;

    if (D_8002D424 & 4) {
        if (D_80074C37 != 0) {
            D_80074C37 -= 1;
            D_80074C39 -= 1;
        } else {
            D_80074C37 = 3;
            D_80074C39 += 3;
        }
    } else if (D_8002D424 & 8) {
        if ((u8) D_80074C37 < 3U) {
            D_80074C37 += 1;
            D_80074C39 += 1;
        } else {
            D_80074C37 = 0;
            D_80074C39 -= 3;
        }
    }
    if (D_8002D424 & 1) {
        if (D_80074C38 != 0) {
            D_80074C38 -= 1;
            D_80074C39 -= 4;
        } else {
            D_80074C38 = 4;
            D_80074C39 += 0x10;
        }
    } else if (D_8002D424 & 2) {
        if ((u8) D_80074C38 < 4U) {
            D_80074C38 += 1;
            D_80074C39 += 4;
        } else {
            D_80074C38 = 0;
            D_80074C39 -= 0x10;
        }
    }
    if (D_8002D424 & 0x700) {
        if ((u8) D_80074C39 < 0x11U) {
            if (M2C_FIELD(((D_80074C39 * 0x1C) + &D_800309F0), u8 *, 2) != 0) {
                D_80031114 = (s32) D_80074C39;
                M2C_FIELD(&D_80044E84, s32 *, 0) = (s32) M2C_FIELD(&D_8002DBD0, s32 *, 4);
                M2C_FIELD(&D_80044E84, s32 *, 4) = (s32) M2C_FIELD(&D_8002DBD0, s32 *, 0x14);
                func_80246F50(-1, 1, M2C_FIELD(&D_8002DBD0, s32 *, 4));
                func_802C074C(-1, 1, 0);
                func_80246F50(-1, 0);
                func_802C074C(-1, 0, 0);
                func_80246F50(0x1D, 1);
                func_802C074C(0x1D, 1, 0);
                M2C_FIELD(&D_8007DB78, s8 *, 0x23) = 1;
                D_80075F22 = 0;
                func_8026B618(1, 1);
                func_8023DF7C(&D_80075568, &D_80075518, 0x87, 0xA, 0x28, 2);
                D_80030C74 = 4;
                D_800752D0 = 0;
                D_800753E4 = 0;
                D_80030C74 = 1;
                M2C_FIELD(&D_8007DB78, s8 *, 0x20) = 1;
                D_80044E9A = 0;
                D_8002D424 = 0;
                func_80268E6C(4, -0x7530);
                D_80074C44 = &D_25D6EC;
                var_v1 = (M2C_UNK **)0x80050000;
                D_8002C1BC = 1;
                goto block_23;
            }
        } else if (D_80074C39 == 0x13) {
            D_80074C44 = &D_25EB34;
            D_8002C1BC = 1;
            var_v1 = &D_80052778;
block_23:
            *var_v1 = &D_25FB40;
        }
    }
}
