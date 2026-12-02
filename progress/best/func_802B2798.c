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

void *func_80103878();
s32 func_80109918();
s32 func_80113AD0();
f32 func_8022EBE8(f32, s32);                        /* extern */
s32 func_802A6508();
s32 func_802A7CD4();

void func_802B2798(void *arg0) {
    f32 temp_fs0;
    f32 temp_fv0;
    f32 var_fv0;
    s32 temp_ret;
    void *temp_a0;
    void *temp_a0_2_1;
    void *temp_a0_2_2;
    void *temp_v0;

    func_802A7CD4();
    do {
    M2C_FIELD(arg0, u8 *, 0x49) = 0xB4;
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xFF;
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
    } while (0);
    M2C_FIELD(arg0, u8 *, 0x50) |= 1;
    M2C_FIELD(arg0, f32 *, 0x38) = *(f32 *)(f32 *)0x2169E8;
    temp_ret = func_80113AD0();
    temp_fs0 = *(f32 *)0x2169EC;
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) (temp_ret % 360);
    temp_fv0 = func_8022EBE8(temp_fs0, (temp_ret / 360) * 3);
    M2C_FIELD(arg0, f32 *, 0x98) = temp_fv0;
    if (temp_fv0 < 0.0f) {
        do { var_fv0 = temp_fv0 - temp_fs0; } while (0);
    } else {
        do { do { do { var_fv0 = temp_fv0 + temp_fs0; } while (0); } while (0); } while (0);
    }
    M2C_FIELD(arg0, f32 *, 0x98) = var_fv0;
    temp_v0 = func_80103878(0x330, 2, 0);
    if (temp_v0 == NULL) {
        M2C_FIELD(arg0, void **, 0xC) = NULL;
    } else {
        do { M2C_FIELD(arg0, void **, 0xC) = temp_v0; } while (0);
        temp_a0 = temp_v0 + 0x28;
        M2C_FIELD(temp_v0, void **, 0x20) = temp_a0;
        temp_a0_2_1 = temp_a0 + 8;
        M2C_FIELD(temp_v0, void **, 0x28) = temp_a0_2_1;
        temp_a0_2_2 = M2C_FIELD(temp_v0, void **, 0x20);
        M2C_FIELD(temp_a0_2_2, void **, 4) = (void *) (temp_a0_2_2 + 0x180);
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        M2C_FIELD(temp_v0, s32 *, 0) = 0;
    }
    do { func_802A6508(arg0, 0x29); } while (0);
    M2C_FIELD(arg0, s32 *, 0x1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216C1A);
    M2C_FIELD(arg0, u8 *, 0x50) |= 2;
}
