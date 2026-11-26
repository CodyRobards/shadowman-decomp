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

M2C_UNK func_802D0B28(s32, s8, M2C_UNK, s32);       /* extern */
extern s32 D_8002D2B4;
extern M2C_UNK D_800305C4;
extern u8 D_800305F4;
extern u8 D_800305F5;
extern u8 D_800305F6;
extern u8 D_800305F7;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern M2C_UNK D_80075568;
extern s8 D_800755D9;
extern s8 D_80075F21;

void func_8025C8FC(s32 arg3) {
    s32 var_a3;
    s8 *var_v0;
    s8 temp_a1;

    var_a3 = arg3;
    if (D_80074BB0 != 7) {
        if (D_80074BB0 < 8) {
            var_v0 = (s8 *)0x80070000;
            if (D_80074BB0 != 6) {

            } else {
                var_v0 = &D_800755D9;
                if (D_80075F21 == 1) {
                    var_a3 = M2C_FIELD(&D_800305C4, s32 *, 0);
                    M2C_FIELD(&D_80075568, s32 *, 0x24) = var_a3;
                    M2C_FIELD(&D_80075568, s32 *, 0x28) = (s32) M2C_FIELD(&D_800305C4, s32 *, 4);
                    M2C_FIELD(&D_80075568, s32 *, 0x2C) = (s32) M2C_FIELD(&D_800305C4, s32 *, 8);
                    M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) D_800305F4;
                    goto block_15;
                }
            }
        } else if (D_80074BB0 != 8) {
            var_v0 = (s8 *)0x80070000;
            if (D_80074BB0 != 0xA) {

            } else {
                var_v0 = &D_800755D9;
                if (D_80075F21 == 1) {
                    var_a3 = M2C_FIELD(&D_800305C4, s32 *, 0x24);
                    M2C_FIELD(&D_80075568, s32 *, 0x24) = var_a3;
                    M2C_FIELD(&D_80075568, s32 *, 0x28) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x28);
                    M2C_FIELD(&D_80075568, s32 *, 0x2C) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x2C);
                    M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) D_800305F7;
                    goto block_15;
                }
            }
        } else {
            var_v0 = &D_800755D9;
            if (D_80075F21 == 1) {
                var_a3 = M2C_FIELD(&D_800305C4, s32 *, 0x18);
                M2C_FIELD(&D_80075568, s32 *, 0x24) = var_a3;
                M2C_FIELD(&D_80075568, s32 *, 0x28) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x1C);
                M2C_FIELD(&D_80075568, s32 *, 0x2C) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x20);
                M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) D_800305F6;
                goto block_15;
            }
        }
    } else {
        var_v0 = &D_800755D9;
        if (D_80075F21 == 1) {
            var_a3 = M2C_FIELD(&D_800305C4, s32 *, 0xC);
            M2C_FIELD(&D_80075568, s32 *, 0x24) = var_a3;
            M2C_FIELD(&D_80075568, s32 *, 0x28) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x10);
            M2C_FIELD(&D_80075568, s32 *, 0x2C) = (s32) M2C_FIELD(&D_800305C4, s32 *, 0x14);
            M2C_FIELD(&D_80075568, u8 *, 0x71) = (u8) D_800305F5;
block_15:
            var_v0 = &D_800755D9;
        }
    }
    temp_a1 = *var_v0;
    D_8002D2B4 = (s32) temp_a1;
    func_802D0B28(D_8005EA14, temp_a1, 1, var_a3);
}
