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

f32 func_802403D4(f32 *, f32 *, M2C_UNK);           /* extern */
M2C_UNK func_802727A0(void *);                      /* extern */
s32 func_80273800(void *);                          /* extern */
M2C_UNK func_802776D8(s32);                         /* extern */
extern M2C_UNK D_212078;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;
extern f32 D_8007B0A4;

s32 func_802725CC(s32 arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    void *temp_v0;

    if (M2C_FIELD(D_8007AFF8, u8 *, 0xE2) != 1) {
        if ((M2C_FIELD(D_8007AFF8, s16 *, 0x20) == -1) && (M2C_FIELD(D_8007AFF8, s8 *, 0x14) <= 0) && !(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x01000000)) {
            if (func_80273800(D_8007AFF8) & 0xFFFF) {
                temp_v0 = (M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078;
                temp_fv0 = M2C_FIELD(temp_v0, f32 *, 0x14);
                temp_fv0f = M2C_FIELD(D_8007AFF8, f32 *, 0x80);
                if ((temp_fv0 * temp_fv0) < temp_fv0f) {
                    temp_fv0_2 = M2C_FIELD(temp_v0, f32 *, 0x18);
                    if (temp_fv0f < (temp_fv0_2 * temp_fv0_2)) {
                        func_802727A0(D_8007AFF8);
                        sp10 = M2C_FIELD(&D_80075568, f32 *, 0x24);
                        sp18 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                        sp14 = M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x213FE8;
                        sp20 = M2C_FIELD(D_8006A4FC, f32 *, 0x24);
                        sp24 = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x30) + *(f32 *)0x213FEC;
                        sp28 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
                        temp_fv0_3 = func_802403D4(&sp10, &sp20, 0x3F800000);
                        D_8007B0A4 = temp_fv0_3;
                        if (temp_fv0_3 == 0.0f) {
                            M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
                            M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
                            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x40);
                            M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
                            func_802776D8(arg0 & 0xFF);
                            return 1;
                        }
                        goto block_9;
                    }
                    /* Duplicate return node #10. Try simplifying control flow for better match */
                    return 0;
                }
            }
            goto block_9;
        }
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return 0;
    }
block_9:
    return 0;
}
