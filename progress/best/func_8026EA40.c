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
M2C_UNK func_80109D88();                            /* extern */
M2C_UNK func_8022DDD0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_80250DC4();                            /* extern */
M2C_UNK func_80251E40();                            /* extern */
M2C_UNK func_8025C2B0();                            /* extern */
M2C_UNK func_8025C8FC();                            /* extern */
M2C_UNK func_802600D8(M2C_UNK);                     /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
s32 func_8026E9E0(s32);                             /* extern */
M2C_UNK func_80275FB8();                            /* extern */
M2C_UNK func_802D0B28(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_802D2B40(s8, u8, M2C_UNK *);           /* extern */
extern M2C_UNK D_209890;
extern s32 D_8002D2B4;
extern s32 D_80030C74;
extern M2C_UNK D_800311A0;
extern s32 D_8005276C;
extern s32 D_8005E9CC;
extern void *D_8005E9F0;
extern M2C_UNK D_8005EA0C;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_80075F20;
extern s8 D_80075F21;

void func_8026EA40(void) {
    s8 temp_s2;

    temp_s2 = M2C_FIELD(((D_80074BB0 * 3) + &D_800311A0), s8 *, 1);
    if (temp_s2 == 1) {
        if (func_8026E9E0(D_80074BB0) != 0) {
            func_80268E6C(1, 0x1388);
            D_8005E9CC = 4;
            D_80075F21 = 0x13;
            return;
        }
        func_8022DDD0(1, 0x1E, 0, 0, 0);
        func_80275FB8();
        if (M2C_FIELD(&D_80075F20, s8 *, 1) == -1) {
            func_8025C2B0();
            return;
        }
        func_80109D88();
        func_80107D8C(0x28, -1, 1, 0x7F);
        D_8005276C = (s32) temp_s2;
        func_802D0B28(D_8005EA14, M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s32 *, 4), 1);
        M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) M2C_FIELD(&D_8005EA0C, u8 *, 3);
        M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) M2C_FIELD(D_8005E9F0, f32 *, 0x24);
        M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) M2C_FIELD(D_8005E9F0, f32 *, 0x28);
        M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) M2C_FIELD(D_8005E9F0, f32 *, 0x2C);
        D_8002D2B4 = M2C_FIELD(&D_8005EA0C, s32 *, 0);
        M2C_FIELD(&D_80075568, s32 *, 0x18) = 0;
        M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) M2C_FIELD(D_8005E9F0, f32 *, 0x30);
        func_802D2B40(M2C_FIELD(&D_80075F20, s8 *, 1), M2C_FIELD(&D_8005EA0C, u8 *, 3), &D_8005EA0C);
        func_8023DF7C(&D_80075568, &D_80075518, 0, 0xA, 0, 2);
        func_802600D8(0);
        func_802600D8(1);
        func_8023DF7C(&D_80075568, &D_80075518, -1, 0xA, 0, 0);
        func_8023DF7C(&D_80075568, &D_80075518, -1, 0xA, 0, (s32) temp_s2);
        func_80268E6C(1, 0x1388);
        D_80030C74 = 4;
        goto block_6;
    }
block_6:
    if (D_80074BB0 >= 6) {
        if (D_80074BB0 >= 9) {
            if (D_80074BB0 == 0xA) {
                func_8025C8FC();
                func_80251E40();
                goto block_11;
            }
        } else {
            func_8025C8FC();
block_11:
            func_80250DC4();
        }
    }
}
