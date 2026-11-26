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
s32 func_80113AD0();                       /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80232BD8(void *, M2C_UNK, M2C_UNK);        /* extern */
f32 func_8023B800(M2C_UNK *, void *);               /* extern */
M2C_UNK func_80267F78(f32, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_802A1140(void *, void *, M2C_UNK, M2C_UNK, f32, s32, f32, s32, s32, s32, s32); /* extern */
extern M2C_UNK D_8007558C;
extern M2C_UNK D_8007DB88;

void func_802A088C(void *arg0) {
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0f;
    s8 temp_v1;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v1 = M2C_FIELD(arg0, s8 *, 0x73);
    if (temp_v1 == 0) {
        if (M2C_FIELD(arg0, f32 *, 0x54) <= *(f32 *)0x215ECC) {
            func_80109318(0x190, arg0, 0);
            M2C_FIELD(arg0, s8 *, 0x73) = 1;
            M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
        }
    } else if (temp_v1 == 1) {
        if (M2C_FIELD(arg0, f32 *, 0x54) <= *(f32 *)0x215ED0) {
            temp_fs0 = *(f32 *)0x215ED4;
            temp_fv0f = (*(f32 *)0x215ED8 - M2C_FIELD(arg0, f32 *, 0x5C)) * (func_8022EC3C(temp_fs0) + temp_fs0);
            M2C_FIELD(arg0, s8 *, 0x73) = 0;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0f;
        } else {
            if (!(func_80113AD0() & 1) && (func_80232BD8(arg0, 0x42C80000, 0) != 0)) {
                func_802A1140(arg0, arg0 + 0x18, 0x3F7AE148, 0x41800000, *(f32 *)0x215EDC, 0x1C, (f32) (func_80113AD0(&D_8007558C) % 3), 0xFF, 0xFF, 0xFF, 2);
            }
            if (func_8023B800(&D_8007558C, arg0) < *(f32 *)0x215EE0) {
                if (M2C_FIELD(arg0, f32 *, 0x10) <= 0.0f) {
                    func_80267F78(*(f32 *)0x215EE4, arg0, 0, -1);
                    M2C_FIELD(arg0, f32 *, 0x10) = *(f32 *)(f32 *)0x215EE8;
                }
            }
        }
    }
    if (M2C_FIELD(arg0, f32 *, 0x10) > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(&D_8007DB88, f32 *, 4));
    }
}
