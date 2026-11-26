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

M2C_UNK func_80109D80();                            /* extern */
M2C_UNK func_80109D88();                            /* extern */
s32 func_8022DEA0();                                /* extern */
M2C_UNK func_8022E66C();                            /* extern */
M2C_UNK func_8022EC80(u8);                          /* extern */
extern M2C_UNK D_25C440;
extern u16 D_80000320;
extern s8 D_8002C1BC;
extern M2C_UNK D_8002DBD0;
extern s32 D_800305A4;
extern M2C_UNK D_80044E84;
extern s32 D_800458F0;
extern M2C_UNK *D_80052778;
extern s32 D_8005E9CC;
extern s32 D_80074BB0;
extern s32 D_80074BF8;
extern u8 D_80074C00;
extern u8 D_8007DB78;
extern u8 D_8007DB98;

void func_8025D7FC(void) {
    if (M2C_FIELD(&D_8005E9CC, s32 *, 0) != -1) {
        if ((D_80074C00 == 1) && (D_80074BF8 == 0) && !(func_8022DEA0() & 0xFF)) {
            if ((D_8007DB98 == 0) && (D_800458F0 == 0) && (M2C_FIELD(&D_8002DBD0, s32 *, 4) != 0x1D) && (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) != 0x1D)) {
                M2C_FIELD(&D_80044E84, s32 *, 0) = (s32) M2C_FIELD(&D_8002DBD0, s32 *, 4);
                M2C_FIELD(&D_80044E84, s32 *, 4) = (s32) M2C_FIELD(&D_8002DBD0, s32 *, 0x14);
            }
            func_80109D80();
            func_80109D88();
            func_8022E66C();
            D_8002C1BC = 1;
            D_80052778 = &D_25C440;
            D_800305A4 = D_80074BB0;
            D_8007DB78 = M2C_FIELD(&D_8005E9CC, u8 *, 3);
            D_80000320 = M2C_FIELD(&D_8005E9CC, u16 *, 2);
            func_8022EC80(M2C_FIELD(&D_8005E9CC, u8 *, 3));
        }
    }
    if (M2C_FIELD(&D_8005E9CC, s32 *, 0) != -1) {
        if (D_80074C00 == 0) {
            D_80074C00 = 1;
        }
        if (D_80074BB0 != 0x14) {
            D_80074BF8 = 0;
            return;
        }
        if (D_80074BF8 != 0) {
            D_80074BF8 -= 1;
        }
    }
}
