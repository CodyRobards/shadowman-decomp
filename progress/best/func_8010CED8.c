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

M2C_UNK func_8010B470(f32);                         /* extern */
M2C_UNK func_8010BD70(void *, u16);                 /* extern */
f32 func_80236880(void *, M2C_UNK *);               /* extern */
M2C_UNK func_8023A0DC(f32, f32, void *, s32, f32 *, void *); /* extern */
extern M2C_UNK D_80052770;
extern void *D_8006A4FC;
extern M2C_UNK D_8007558C;
extern void *D_8007AFF8;

void func_8010CED8(void *arg0, void *arg1, s32 arg2) {
    s32 sp1C;
    s32 sp20;
    f32 sp18;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f12;
    s16 temp_v1;
    u8 temp_v0;
    void *temp_a0;
    void *temp_v0_2;

    if (arg2 != 0) {
        if (arg2 == 3) {
            M2C_FIELD(D_8006A4FC, f32 *, 0x1C) = func_80236880(D_8006A4FC + 0x24, &D_8007558C);
            goto block_7;
        }
    } else {
        var_f12 = M2C_FIELD(arg1, f32 *, 0x1C) * *(f32 *)0x101FF8 * (f32) M2C_FIELD(arg1, u8 *, 0x4B);
        temp_v0 = M2C_FIELD(arg1, u8 *, 0x4A);
        var_f0 = (f32) temp_v0;
        if ((var_f0 < var_f12) || (var_f0 = (f32) -(s32) temp_v0, (var_f12 < var_f0))) {
            var_f12 = var_f0;
        }
        func_8010B470(var_f12);
        if (fabs((f64) M2C_FIELD(arg1, f32 *, 0x1C)) < (f64) M2C_FIELD(arg1, u8 *, 0x4C)) {
block_7:
            M2C_FIELD(arg0, s8 *, 0x10) = 1;
            return;
        }
        func_8010BD70(arg1, M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 4));
        temp_a0 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
        temp_v1 = M2C_FIELD(temp_a0, s16 *, 4);
        if (temp_v1 == M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 4)) {
            temp_v0_2 = (temp_v1 * 0x38) + M2C_FIELD(temp_a0, s32 *, 0x30);
            temp_f20 = M2C_FIELD(temp_v0_2, f32 *, 0x24);
            func_8023A0DC(M2C_FIELD(temp_v0_2, f32 *, 0xC), M2C_FIELD(temp_v0_2, f32 *, 0x10), temp_a0, M2C_FIELD(temp_v0_2, s32 *, 0x14), &sp18, D_8006A4FC + 0x34);
            temp_f2 = (f32) M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(D_8006A4FC, f32 *, 0xC) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0xC) + (-sp18 * temp_f2));
            M2C_FIELD(D_8006A4FC, f32 *, 0x10) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x10) + (-sp1C * temp_f2));
            temp_f4 = M2C_FIELD(D_8006A4FC, f32 *, 0x14) + (-sp20 * temp_f2);
            M2C_FIELD(D_8006A4FC, f32 *, 0x14) = temp_f4;
            M2C_FIELD(D_8006A4FC, f32 *, 0xC) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0xC) * temp_f20);
            M2C_FIELD(D_8006A4FC, f32 *, 0x14) = (f32) (temp_f4 * temp_f20);
            if (M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), u16 *, 0x1C) & 0x20) {
                M2C_FIELD(D_8006A4FC, f32 *, 0x10) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x10) * temp_f20);
            }
        }
    }
}
