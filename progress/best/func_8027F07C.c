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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80109318();
s32 func_80113AD0();
s32 func_80270090();
f32 func_802701A4(f32, f32, s32, s32, f32, f64);    /* extern */
s32 func_80271F88();
s32 func_802721D8();
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern s32 D_80075568;
extern void *D_8007AFF8;
extern s32 D_8007B110;

void func_8027F07C(void) {
    s32 *var_v0;
    s32 temp_v0;
    u16 temp_a0;
    s32 temp;

    temp_a0 = (u16) (*(s16 *)((s8 *)D_8007AFF8 + 0xA2));
    if ((*(s16 *)((s8 *)D_8007AFF8 + 0xA2)) == 0) {
        do { var_v0 = &D_80074BB0; } while (0);
        if ((*(s16 *)((s8 *)(*(void **)((s8 *)D_8007AFF8 + 0x10C)) + 4)) != 5) {
            (*(s16 *)((s8 *)D_8007AFF8 + 0xA2)) = (s16) ((func_80113AD0(temp_a0) & 0x3F) + 0x3F);
            func_80271F88(5, 0x64);
            do { var_v0 = (s32 *)0x80070000; } while (0);
        }
    } else {
        (*(s16 *)((s8 *)D_8007AFF8 + 0xA2)) = (s16) (temp_a0 - 1);
        do { var_v0 = &D_80074BB0; } while (0);
    }
    temp = *var_v0;
    if (temp == 0x17) {
        temp_v0 = D_8007B110 - 1;
        D_8007B110 = temp_v0;
        if (temp_v0 <= 0) {
            goto block_7;
        }
    } else {
block_7:
        if (func_802701A4((*(f32 *)((s8 *)D_80075568 + 0x24)), (*(f32 *)((s8 *)D_80075568 + 0x28)), (*(s32 *)((s8 *)D_80075568 + 0x2C)), (*(s32 *)((s8 *)D_8006A4FC + 0x24)), (*(f32 *)((s8 *)D_8006A4FC + 0x28)), *(f64 *)(f32 *)0x2148CC) != *(f32 *)0x2148D0) {
            func_80109318(0x62, D_8006A4FC + 0x24, 0);
            func_80271F88(1, 0x64);
            (*(s16 *)((s8 *)D_8007AFF8 + 0x92)) = 2;
            func_80270090(3);
        } else {
            if (((func_802721D8(0xFF) % 200) << 0x10) == 0) {
                func_80109318(0x62, D_8006A4FC + 0x24, 0);
                func_80271F88(1, 0x64);
                (*(s8 *)((s8 *)D_8007AFF8 + 0x51)) = 3;
                (*(s16 *)((s8 *)D_8007AFF8 + 0x92)) = 2;
                (*(s32 *)((s8 *)D_8007AFF8 + 0x44)) = (s32) ((*(s32 *)((s8 *)D_8007AFF8 + 0x44)) & ~1);
                func_80270090(3);
            }
        }
    }
}
