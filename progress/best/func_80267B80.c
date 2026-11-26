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

M2C_UNK func_80109318(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, s32, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_80247F98(s32);                         /* extern */
s32 func_80267AF4();                         /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8026B618(M2C_UNK, M2C_UNK);            /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_802A2388(); /* extern */
M2C_UNK func_802D2B40(M2C_UNK);                     /* extern */
extern s32 D_80030C74;
extern s32 D_80074BB0;
extern s32 D_800752D0;
extern s32 D_800753E4;
extern s32 D_80075510;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern s32 D_800755F8;
extern void *D_8007BD6C;
extern M2C_UNK D_8007DC30;

void func_80267B80(s32 arg0, s32 arg1, M2C_UNK arg2) {
    M2C_UNK *var_a0_2;
    s32 var_a0;
    s32 var_a2;

    func_8022B588(&D_8007DC30);
    func_8022B090();
    if (D_800752D0 != 0) {
        D_800752D0 = 0;
        D_800753E4 = 0;
        D_80030C74 = 1;
    }
    if (!(M2C_FIELD(&D_80075518, u16 *, 0x1C) & 4)) {
        if (func_8026E2F4(0x8A) != 0) {
            func_80109318(0xC0, &D_8007558C, 0);
            func_8023DF7C(&D_8007558C - 0x24, &D_80075518, func_80267AF4(), 0xA, 0x4B, 2);
            func_802D2B40(0x10);
            return;
        }
        func_80268E6C(4, -0x2710);
        func_8026B618(0, 0);
        func_8026B618(1, 0);
        if (D_800755F8 != 0) {
            func_80109318(0xC3, &D_8007558C, 0);
            func_8023DF7C(&D_8007558C - 0x24, &D_80075518, 0x67, 0xA, 0x78, 2);
            if (arg1 == 3) {
                var_a0 = 3;
            } else {
                if (D_80074BB0 == 0) {

                }
                var_a0 = 0xA;
            }
            func_802A2388(var_a0, arg0, arg2, 0);
            return;
        }
        if (arg1 != 5) {
            if (arg1 < 6) {
                if (arg1 != 3) {
                    goto block_25;
                }
                func_80109318(0xC1, &D_8007558C, 0);
                func_802A2388(3, arg0, arg2, 0, 0x6E);
                var_a0_2 = &D_8007558C - 0x24;
                var_a2 = 0xB1;
                goto block_26;
            }
            if (arg1 != 8) {
                if (arg1 != 9) {
block_25:
                    func_80109318(0xC0, (M2C_UNK *)0x8007558C, 0);
                    func_802A2388(arg1, arg0, arg2, 0, 0x6E);
                    var_a0_2 = (M2C_UNK *)0x80075568;
                    var_a2 = func_80267AF4();
                } else {
                    func_80109318(0xC2, &D_8007558C, 0);
                    func_802A2388(9, arg0, arg2, 0, 0x6E);
                    var_a0_2 = &D_8007558C - 0x24;
                    var_a2 = 0xB2;
                }
                goto block_26;
            }
            func_802A2388(8, arg0, arg2, 0, 0x6E);
            func_8023DF7C(&D_80075568, &D_80075518, 0xB0, 0xA, 0x4B, 2);
            func_80247F98(D_80075510);
            return;
        }
        if (M2C_FIELD(((M2C_FIELD(D_8007BD6C, s32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(D_8007BD6C, M2C_UNK **, 8), s32 *, 8)), s32 *, 4) == 1) {
            func_802A2388(3, arg0, arg2, 1, 0x6E);
            func_80109318(0xC1, &D_8007558C, 0);
            var_a0_2 = &D_8007558C - 0x24;
            var_a2 = 0xB1;
block_26:
            func_8023DF7C(var_a0_2, &D_80075518, var_a2, 0xA, 0x4B, 2);
        } else {
            func_8023DF7C(&D_80075568, &D_80075518, func_80267AF4(3), 0xA, 0x4B, 2);
            func_802A2388(5, arg0, arg2, 0, 0x6E);
        }
    }
}
