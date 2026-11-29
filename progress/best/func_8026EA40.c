extern u8 D_800311A0[];
extern s32 D_80074BB0;
extern s32 D_8005E9CC;
extern s8 D_80075F21;
extern s8 D_80075F20[];
extern s32 D_8005276C;
extern s32 D_8005EA14;
extern u8 D_209890[];
extern u8 D_80075568[];
extern u8 D_8005EA0C[];
extern u8 *D_8005E9F0;
extern s32 D_8002D2B4;
extern u8 D_80075518[];
extern s32 D_80030C74;
extern s32 func_8026E9E0(void);
extern void func_80268E6C(s32, s32);
extern void func_8022DDD0(s32, s32, s32, s32, s32);
extern void func_80275FB8(void);
extern void func_8025C2B0(void);
extern void func_80109D88(void);
extern void func_80107D8C(s32, s32, s32, s32);
extern void func_802D0B28(s32, s32, s32);
extern void func_802D2B40(s32);
extern void func_8023DF7C(void *, void *, s32, s32, s32, s32);
extern void func_802600D8(s32);
extern void func_8025C8FC(void);
extern void func_80251E40(void);
extern void func_80250DC4(void);

void func_8026EA40(void) {
    s8 temp_s2;
    s8 *temp;

    temp = (s8 *)D_800311A0;
    temp += D_80074BB0 * 3;
    { s8 *__fence_temp; do { __fence_temp = temp; } while (0); temp_s2 = __fence_temp[1]; }
    if (temp_s2 == 1) {
        if (func_8026E9E0() != 0) {
            func_80268E6C(1, 0x1388);
            D_8005E9CC = 4;
            D_80075F21 = 0x13;
            return;
        }
        func_8022DDD0(1, 0x1E, 0, 0, 0);
        func_80275FB8();
        if (D_80075F20[1] == -1) {
            func_8025C2B0();
            return;
        }
        func_80109D88();
        func_80107D8C(0x28, -1, 1, 0x7F);
        D_8005276C = temp_s2;
        {
            u8 *q = D_209890;
            q += D_80074BB0 * 0x34;
            func_802D0B28(D_8005EA14, *(s32 *)(q + 4), 1);
        }
        D_80075568[0x71] = D_8005EA0C[3];
        *(f32 *)(D_80075568 + 0x24) = *(f32 *)(D_8005E9F0 + 0x24);
        *(f32 *)(D_80075568 + 0x28) = *(f32 *)(D_8005E9F0 + 0x28);
        *(f32 *)(D_80075568 + 0x2C) = *(f32 *)(D_8005E9F0 + 0x2C);
        __repair_rows: { D_8002D2B4 = *(s32 *)D_8005EA0C;
        *(s32 *)(D_80075568 + 0x18) = 0;
        *(f32 *)(D_80075568 + 0x1C) = *(f32 *)(D_8005E9F0 + 0x30);
        func_802D2B40(D_80075F20[1]);
        func_8023DF7C(D_80075568, D_80075518, 0, 0xA, 0, 2);
        func_802600D8(0);
        func_802600D8(1);
        func_8023DF7C(D_80075568, D_80075518, -1, 0xA, 0, 0);
        func_8023DF7C(D_80075568, D_80075518, -1, 0xA, 0, temp_s2); }
if (0) goto __repair_rows;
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
                return;
            }
        } else {
            func_8025C8FC();
            func_80250DC4();
        }
    }
}
