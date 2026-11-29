#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 func_8023DF7C();
s32 func_802C2DD4();
s32 func_802C2DDC();
s32 func_802C2DE4();
extern f32 D_8002D418;
extern s32 D_8002D420;
extern s32 D_80075518;
extern s32 D_80075568;

void func_802C2CC0(void) {
    if (D_8002D420 & 1) {
        if (((D_8002D420 & 0x24) == 0x24) || (D_8002D420 & 0x800000)) {
            func_802C2DDC(&D_80075568, &D_80075518, 0xA6, 0xA);
            return;
        }
        if (((D_8002D420 & 0x28) == 0x28) || (D_8002D420 & 0x01000000)) {
            func_802C2DDC(&D_80075568, &D_80075518, 0xA7, 0xA);
            return;
        }
        if (D_8002D418 < *(f32 *)0x2183A0) {
            func_802C2DD4(&D_80075568, &D_80075518);
            return;
        }
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0) {
            func_802C2DE4(&D_80075568, &D_80075518, 2, 0xA);
            return;
        }
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 1) {
            func_802C2DE4(&D_80075568, &D_80075518, 3, 0xA);
            return;
        }
        func_8023DF7C(((s32 *) ((u8 *) D_80075518 + 0x50)), &D_80075518, 4, 0xA, 0x4B, 2);
        goto block_19;
    }
block_19:
    if ((D_8002D420 & 2) && ((D_8002D420 & 0x24) != 0x24) && ((D_8002D420 & 0x28) != 0x28)) {
        func_8023DF7C(&D_80075568, &D_80075518, 9, 0xA, 0x28, 2);
    }
}
