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

M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, M2C_UNK *, void *, f32, f32 *, void *); /* extern */
M2C_UNK func_80240418(f32 *, f32 *, f32, M2C_UNK);  /* extern */
M2C_UNK func_80273868();                 /* extern */
M2C_UNK func_80273898();                 /* extern */
f32 func_802738C8(f32, f32, f32, f32, f32);         /* extern */
M2C_UNK func_80273FB8(void *);                      /* extern */
s32 func_80276148();                                /* extern */
extern M2C_UNK D_212078;
extern s32 D_800311F0;
extern void *D_8006A4FC;
extern M2C_UNK D_8006A510;
extern s32 D_8006A588;
extern f32 D_8007AFE4;
extern void *D_8007AFF8;
extern u16 D_8007B0A2;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x60, 0x64], gap at: 0x58. */
void func_80276EC0(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 temp_f14;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    u8 var_v0;
    void *temp_a1;

    M2C_FIELD(D_8007AFF8, s8 *, 0x39) = 0;
    M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & ~8);
    if ((M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000) || (arg3 & 0x20)) {
        func_80273868(D_8007AFF8);
    }
    M2C_FIELD(D_8006A4FC, f32 *, 0x24) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x24) + arg0);
    M2C_FIELD(D_8006A4FC, f32 *, 0x2C) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x2C) + arg2);
    if (arg3 & 0x20) {
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + arg1);
        goto block_28;
    }
    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000)) {
        var_v0 = 0x28;
        if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) != *(f32 *)0x2142AC) {
            var_v0 = 0x14;
        }
        M2C_FIELD(D_8007AFF8, u8 *, 0x3E) = var_v0;
        temp_f3 = func_802738C8(M2C_FIELD(D_8006A4FC, f32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), M2C_FIELD(D_8006A4FC, f32 *, 0x2C), arg0, arg2);
        if (M2C_FIELD(&D_8006A510, s32 *, 0x78) == 1) {
            if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142B0) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xD8) = (f32) M2C_FIELD(&D_8006A510, f32 *, 0x84);
                M2C_FIELD(D_8007AFF8, s32 *, 0xDC) = (s32) (M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x90), u16 *, 8) * 0x10));
                M2C_FIELD(D_8007AFF8, s16 *, 0xE0) = (s16) M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x90), u8 *, 2);
            }
        } else {
            M2C_FIELD(D_8007AFF8, s32 *, 0xDC) = 0;
        }
        temp_f14 = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + arg1;
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = temp_f14;
        if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142B4) {
            temp_f2 = fabsf(temp_f14 - temp_f3);
            if (temp_f2 != 0.0f) {
                if (temp_f2 <= D_8007AFE4) {
                    M2C_FIELD(D_8006A4FC, f32 *, 0x28) = temp_f3;
                }
            }
        }
        if (((f64) D_8007AFE4 < fabs((f64) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) - temp_f3))) || (M2C_FIELD(D_8007AFF8, f32 *, 0x8C) < *(f32 *)0x2142B8)) {
            M2C_FIELD(D_8007AFF8, s8 *, 0x39) = 1;
            func_80273898();
            M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0xC) = 0;
            M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x14) = 0;
            M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x10) = 0;
            if ((M2C_FIELD(D_8007AFF8, s16 *, 0x5A) > 0) && (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) == 0) && (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000)) {
                if ((u32) (func_80276148() & 0xFFFF) >= 6U) {
                    M2C_FIELD(D_8007AFF8, u16 *, 0x22) = (u16) D_8007B0A2;
                    M2C_FIELD(D_8007AFF8, u16 *, 0x18) = (u16) D_8007B0A2;
                    M2C_FIELD(D_8007AFF8, s8 *, 0x4F) = 4;
                }
                M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) | 8);
                goto block_37;
            }
        } else {
            goto block_28;
        }
    } else {
block_28:
        sp18 = M2C_FIELD(D_8006A4FC, f32 *, 0x24);
        sp20 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
        sp1C = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x38);
        temp_f20 = (f32) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), u8 *, 0x3C);
        temp_a1 = D_8006A4FC + 0x34;
        func_8023A0DC(0, 0, &D_212078, temp_a1, temp_f20, &sp28, temp_a1);
        D_800311F0 = 1;
        sp28 += sp18;
        sp2C += sp1C;
        sp30 += sp20;
        func_80240418(&sp18, &sp28, temp_f20, 1);
        D_800311F0 = 0;
        if ((D_8006A588 == 1) && (M2C_FIELD(D_8007AFF8, u8 *, 0x40) != 0x24)) {
            if (M2C_FIELD(D_8007AFF8, u8 *, 0x38) != 0xB) {
                M2C_FIELD(D_8007AFF8, s8 *, 0x39) = (s8) D_8006A588;
                func_80273898(D_8007AFF8, D_8006A588);
                M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0xC) = 0;
                M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x14) = 0;
                M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x10) = 0;
                if ((M2C_FIELD(D_8007AFF8, s16 *, 0x5A) > 0) && (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) == 0) && (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000)) {
                    if ((u32) (func_80276148() & 0xFFFF) >= 6U) {
                        M2C_FIELD(D_8007AFF8, u16 *, 0x22) = (u16) D_8007B0A2;
                        M2C_FIELD(D_8007AFF8, u16 *, 0x18) = (u16) D_8007B0A2;
                        M2C_FIELD(D_8007AFF8, s8 *, 0x4F) = 4;
                    }
                    M2C_FIELD(D_8007AFF8, s8 *, 0x4C) = 5;
block_37:
                    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x400000);
                    func_80273FB8(D_8007AFF8);
                }
            } else {
                goto block_39;
            }
        } else {
block_39:
            if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000) && !(arg3 & 0x20) && ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142BC)) {
                func_80273868(D_8007AFF8, D_8006A588);
            }
        }
    }
}
