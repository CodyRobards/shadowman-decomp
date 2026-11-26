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

s32 func_8010E8F0(f32 *, void *, M2C_UNK);          /* extern */
M2C_UNK func_8023E724(s32, M2C_UNK, s32 *, f32 *);  /* extern */
extern void *D_8007AFF8;
extern void *D_8007B1A0;

void func_80283840(void) {
    s32 sp24;
    s32 sp28;
    s32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp20;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;

    sp10 = 0;
    sp14 = 0;
    sp18 = *(f32 *)0x214CDC;
    func_8023E724(M2C_FIELD(D_8007AFF8, s32 *, 0x10C), 0x13, &sp10, &sp20);
    if (M2C_FIELD(D_8007B1A0, u8 *, 0x66) == 0) {
        temp_fv0f = sp20 - M2C_FIELD(D_8007B1A0, f32 *, 0x144);
        temp_fv1f = sp24 - M2C_FIELD(D_8007B1A0, f32 *, 0x148);
        temp_fv0 = sp28 - M2C_FIELD(D_8007B1A0, f32 *, 0x14C);
        if (*(f32 *)0x214CE0 < ((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0))) {
            if (func_8010E8F0(&sp20, D_8007B1A0 + 0x144, 0x41D80001) & 0xFF) {
                M2C_FIELD(D_8007B1A0, u8 *, 0x66) = 1U;
            }
        }
    }
    M2C_FIELD(D_8007B1A0, f32 *, 0x144) = sp20;
    M2C_FIELD(D_8007B1A0, f32 *, 0x148) = sp24;
    M2C_FIELD(D_8007B1A0, f32 *, 0x14C) = sp28;
}
