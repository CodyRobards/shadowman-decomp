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
s32 func_80232BD8(void *, M2C_UNK, M2C_UNK);        /* extern */
f32 func_8023B800(M2C_UNK *, s32 *);                /* extern */
M2C_UNK func_80267F78(f32, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_802A0D54(void *);                      /* extern */
extern M2C_UNK D_8007558C;
extern M2C_UNK D_8007DB88;

void func_802A0B68(void *arg0) {
    s32 sp10;
    f32 sp14;
    s32 sp18;
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 var_s1;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        if (M2C_FIELD(arg0, f32 *, 0x54) <= *(f32 *)0x215EFC) {
            func_80109318(0x18B, arg0, 0);
            M2C_FIELD(arg0, s8 *, 0x73) = 1;
            M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
        }
    } else if (M2C_FIELD(arg0, f32 *, 0x54) <= *(f32 *)0x215F00) {
        M2C_FIELD(arg0, s8 *, 0x73) = 0;
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg0, f32 *, 0x10);
    } else {
        if (func_80232BD8(arg0, 0x42C80000, 0) != 0) {
            func_802A0D54(arg0);
        }
        if (M2C_FIELD(arg0, f32 *, 0x14) <= 0.0f) {
            sp10 = M2C_FIELD(arg0, s32 *, 0);
            sp14 = M2C_FIELD(arg0, f32 *, 4);
            sp18 = M2C_FIELD(arg0, s32 *, 8);
            sp14 += *(f32 *)0x215F04;
            var_s1 = 0;
            if ((func_8023B800(&D_8007558C, &sp10) < *(f32 *)0x215F08) || (sp14 += *(f32 *)0x215F0C, (func_8023B800(&D_8007558C, &sp10) < *(f32 *)0x215F10))) {
                var_s1 = 1;
            }
            if (var_s1 != 0) {
                func_80267F78(*(f32 *)0x215F14, arg0, 3, -1);
                M2C_FIELD(arg0, f32 *, 0x14) = *(f32 *)(f32 *)0x215F18;
            }
        }
    }
    temp_fv0f = M2C_FIELD(arg0, f32 *, 0x14);
    if (temp_fv0f > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_fv0f - M2C_FIELD(&D_8007DB88, f32 *, 4));
    }
}
