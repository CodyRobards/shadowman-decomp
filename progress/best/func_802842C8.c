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

M2C_UNK func_8023E724(s32, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_802A1CA4(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK, f32, f32, s32); /* extern */
extern M2C_UNK D_80033A00;
extern M2C_UNK D_80033A10;
extern M2C_UNK D_80033A1C;
extern void *D_8006A4FC;
extern s32 D_8007AF84;
extern void *D_8007AFF8;
extern M2C_UNK D_8007B1B0;
extern M2C_UNK D_8007B1C0;

void func_802842C8(s32 arg0) {
    f32 temp_f4;
    f32 temp_f5;
    f64 var_f6;
    u16 temp_v0;
    void *temp_v0_2;
    void *temp_v1;

    temp_v0 = M2C_FIELD(D_8007AFF8, u16 *, 0x9E) - 1;
    M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = temp_v0;
    if ((temp_v0 << 0x10) <= 0) {
        M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = 2U;
        M2C_FIELD(D_8007AFF8, u16 *, 0x94) = (u16) ((M2C_FIELD(D_8007AFF8, u16 *, 0x94) + 1) & 3);
    }
    func_8023E724(D_8007AF84, M2C_FIELD(&D_80033A00, s32 *, 0), &D_80033A1C, &D_8007B1C0);
    temp_v1 = &D_80033A00 + 4;
    temp_f5 = M2C_FIELD(temp_v1, f32 *, 4);
    temp_v0_2 = D_8006A4FC + 0x34;
    temp_f4 = M2C_FIELD(temp_v1, f32 *, 8);
    M2C_FIELD(&D_8007B1B0, f32 *, 0) = (f32) ((M2C_FIELD(&D_80033A00, f32 *, 4) * M2C_FIELD(D_8006A4FC, f32 *, 0x34)) + (temp_f5 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 8)));
    M2C_FIELD(&D_8007B1B0, f32 *, 4) = (f32) ((M2C_FIELD(&D_80033A00, f32 *, 4) * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 0x14)));
    M2C_FIELD(&D_8007B1B0, f32 *, 8) = (f32) ((M2C_FIELD(&D_80033A00, f32 *, 4) * M2C_FIELD(temp_v0_2, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 0x20)));
    var_f6 = (f64) arg0;
    if (arg0 < 0) {
        var_f6 += *(f64 *)0x214D98;
    }
    func_802A1CA4(&D_8007B1C0, &D_8007B1B0, &D_80033A10, 0x1B, (f32) var_f6, M2C_FIELD(D_8007AFF8, f32 *, 0xB0), 0);
}
