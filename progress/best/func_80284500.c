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
s32 func_80113AD0();                 /* extern */
f32 func_802701A4(f32, f32, void *, s32, s32, f32, f64); /* extern */
M2C_UNK func_80270E0C(f32, void *);                 /* extern */
M2C_UNK func_80270E5C();                            /* extern */
M2C_UNK func_802745C4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80284744();                            /* extern */
M2C_UNK func_80284A00();                            /* extern */
M2C_UNK func_80284B3C();                            /* extern */
extern void *D_8006A4FC;
extern M2C_UNK D_8007AFF8;

void func_80284500(void) {
    s16 temp_v0;
    s16 temp_v0_3;
    s32 temp_hi;
    s32 temp_ret;
    s32 temp_v0_2;
    u8 temp_v1;

    func_80270E5C();
    temp_v1 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u8 *, 0x3B);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_802745C4(-1, -1, -1, 0);
        return;
    case 1:
        if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA2) > 0) {
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA8) > 0) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA8) = (s16) ((u16) M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA8) - 1);
                return;
            }
            temp_v0 = (u16) M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA2) - 1;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA2) = temp_v0;
            if ((temp_v0 << 0x10) <= 0) {
                func_80109318(0x7F, D_8006A4FC + 0x24, 0);
                temp_ret = func_80113AD0();
                temp_hi = (temp_ret % 360) / 6;
                temp_v0_2 = (s32) (temp_ret % 360) >> 0x1F;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, -0x5008), s16 *, 0xA6) = -6;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, -0x5008), s16 *, 0xA4) = (s16) (temp_hi - temp_v0_2);
                if (func_80113AD0(M2C_FIELD(&D_8007AFF8, void **, -0x5008), 0x2AAAAAAB) & 1) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, -0x5008), s16 *, 0xA6) = 6;
                }
            }
            goto block_10;
        }
block_10:
        if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA4) > 0) {
            func_80270E0C((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA6), M2C_FIELD(&D_8007AFF8, void **, 0));
            temp_v0_3 = (u16) M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA4) - 1;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA4) = temp_v0_3;
            if ((temp_v0_3 << 0x10) <= 0) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u16 *, 0xA0) = 0U;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA2) = (s16) ((func_80113AD0() & 0x1F) + 0x1F);
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s16 *, 0xA8) = (s16) ((func_80113AD0() & 0x1F) + 0xF);
                return;
            }
        } else {
void *__repair_cached_pointer = D_8006A4FC;

            M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u16 *, 0xA0) = (u16) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u16 *, 0xA0) - 1);
            if ((func_802701A4(M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), f32 *, 0xC8), M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), f32 *, 0xCC), M2C_FIELD(&D_8007AFF8, void **, 0), M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), s32 *, 0xD0), M2C_FIELD(__repair_cached_pointer, s32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), *(f64 *)(f32 *)0x214DA0) != *(f32 *)0x214DA4) || ((s16) M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u16 *, 0xA0) <= 0)) {
                if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, void **, 0), u16 *, 0x90) == 0) {
                    func_80284A00();
                } else {
                    func_80284B3C();
                }
            }
        default:
            func_80284744();
            return;
        }
        break;
    }
}
