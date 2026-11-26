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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
s32 func_80113AD0(u16);                             /* extern */
M2C_UNK func_80270090(M2C_UNK);                     /* extern */
f32 func_802701A4(f32, f32, s32, s32, f32, f32, f32); /* extern */
M2C_UNK func_80271F88(M2C_UNK, M2C_UNK);            /* extern */
s32 func_802721D8(M2C_UNK);                         /* extern */
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;
extern s32 D_8007B110;

void func_8027F07C(void) {
    s32 *var_v0;
    s32 temp_v0;
    u16 temp_a0;

    temp_a0 = (u16) M2C_FIELD(D_8007AFF8, s16 *, 0xA2);
    if (M2C_FIELD(D_8007AFF8, s16 *, 0xA2) == 0) {
        var_v0 = &D_80074BB0;
        if (M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), s16 *, 4) != 5) {
            M2C_FIELD(D_8007AFF8, s16 *, 0xA2) = (s16) ((func_80113AD0(temp_a0) & 0x3F) + 0x3F);
            func_80271F88(5, 0x64);
            var_v0 = (s32 *)0x80070000;
        }
    } else {
        M2C_FIELD(D_8007AFF8, s16 *, 0xA2) = (s16) (temp_a0 - 1);
        var_v0 = &D_80074BB0;
    }
    if (*var_v0 == 0x17) {
        temp_v0 = D_8007B110 - 1;
        D_8007B110 = temp_v0;
        if (temp_v0 <= 0) {
            goto block_7;
        }
    } else {
block_7:
        if (func_802701A4(M2C_FIELD(&D_80075568, f32 *, 0x24), M2C_FIELD(&D_80075568, f32 *, 0x28), M2C_FIELD(&D_80075568, s32 *, 0x2C), M2C_FIELD(D_8006A4FC, s32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), M2C_FIELD(D_8006A4FC, f32 *, 0x2C), *(f32 *)0x2148CC) != *(f32 *)0x2148D0) {
            func_80109318(0x62, D_8006A4FC + 0x24, 0);
            func_80271F88(1, 0x64);
            M2C_FIELD(D_8007AFF8, s16 *, 0x92) = 2;
            goto block_11;
        }
        if (((func_802721D8(0xFF) % 200) << 0x10) == 0) {
            func_80109318(0x62, D_8006A4FC + 0x24, 0);
            func_80271F88(1, 0x64);
            M2C_FIELD(D_8007AFF8, s8 *, 0x51) = 3;
            M2C_FIELD(D_8007AFF8, s16 *, 0x92) = 2;
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~1);
block_11:
            func_80270090(3);
        }
    }
}
