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

M2C_UNK func_8021E990(M2C_UNK32, M2C_UNK32, u8, u8, s32, M2C_UNK, f32, f32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_8025DAB8(s32 *, M2C_UNK *);            /* extern */
M2C_UNK func_8025DCDC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
extern s32 D_8002C1B0;
extern s32 D_8002C754;
extern M2C_UNK D_800619F0;

void func_802AD8A4(void *arg0) {
    M2C_UNK sp30;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    M2C_UNK32 sp54;
    M2C_UNK32 sp58;
    s32 sp5C;
    f32 sp60;
    M2C_UNK sp64;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    s8 spA0;
    s32 spB0;
    f32 temp_f5;
    s32 temp_a0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s0;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x51);
    if (temp_v0 == 0) {
        temp_v0_2 = func_80296738(0x26);
        D_8002C1B0 = temp_v0_2;
        if (temp_v0_2 != 0) {
            func_8021E990(M2C_FIELD(arg0, M2C_UNK32 *, 0x54), M2C_FIELD(arg0, M2C_UNK32 *, 0x58), M2C_FIELD(&D_800619F0, u8 *, 1), M2C_FIELD(&D_800619F0, u8 *, 2), M2C_FIELD(arg0, s32 *, 0x5C), 0x42400000, *(f32 *)0x216694, *(f32 *)0x216698, (s32) M2C_FIELD(&D_800619F0, u8 *, 0), (s32) M2C_FIELD(&D_800619F0, u8 *, 1), (s32) M2C_FIELD(&D_800619F0, u8 *, 2), (s32) M2C_FIELD(&D_800619F0, u8 *, 3), temp_v0_2);
        }
    } else if ((temp_v0 >= 0) && (temp_v0 < 3)) {
        temp_v0_3 = func_80296738(D_8002C754);
        spB0 = temp_v0_3;
        if (temp_v0_3 != 0) {
            var_s0 = (s32) ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x21669C);
            if (var_s0 > 0) {
                if (var_s0 >= 0x100) {
                    var_s0 = 0xFF;
                }
                sp54 = M2C_FIELD(arg0, M2C_UNK32 *, 0x54);
                sp58 = M2C_FIELD(arg0, M2C_UNK32 *, 0x58);
                sp5C = M2C_FIELD(arg0, s32 *, 0x5C);
                sp48 = M2C_FIELD(arg0, s32 *, 0x84);
                sp4C = M2C_FIELD(arg0, s32 *, 0x88);
                sp50 = M2C_FIELD(arg0, s32 *, 0x8C);
                sp94 = func_802968C0(0x11, 0);
                sp9C = 0;
                sp98 = 0;
                spA0 = 0xFF;
                temp_f5 = *(f32 *)0x2166A0;
                sp60 = temp_f5 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f5);
                func_8025DAB8(&sp48, &sp64);
                temp_a0 = var_s0 & 0xFF;
                func_8025DCDC(temp_a0, temp_a0, temp_a0, temp_a0);
                func_8025DD7C(&sp30, 6, 0x46, -1);
            }
        }
    }
}
