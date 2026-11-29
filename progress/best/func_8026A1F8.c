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

M2C_UNK func_80268FE4(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_802690B4(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_80075AA8;
extern s32 D_80075AC0;

s32 func_8026A1F8(M2C_UNK *arg0, M2C_UNK arg1) {
    M2C_UNK *hoist_D_80075AA8;
    M2C_UNK *var_a0;
    M2C_UNK var_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a0 == NULL) {
        hoist_D_80075AA8 = &D_80075AA8;
        if ((M2C_FIELD(hoist_D_80075AA8, s32 *, 0x40) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x44) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x48) != 0) || !(M2C_FIELD(hoist_D_80075AA8, s32 *, 0x14) & 1)) {
            var_a0 = &D_80075AA8;
            var_a1 = 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x40) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x44) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x48) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) = 0xB4;
            if (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x14) & 1) {
                goto block_7;
            }
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 1;
        } else {
block_7:
            temp_v0 = M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) - 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) = temp_v0;
            if (temp_v0 < 0) {
                M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 0;
            }
        }
        if (D_80075AC0 == 1) {
            func_80268FE4(var_a0, var_a1);
        }
    } else {
        if ((M2C_FIELD(hoist_D_80075AA8, s32 *, 0x40) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x44) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x4C) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x50) != 0) || (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x54) != 0) || !(M2C_FIELD(hoist_D_80075AA8, s32 *, 0x14) & 1)) {
            var_a0 = &D_80075AA8;
            var_a1 = 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x40) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x44) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x4C) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x50) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x54) = 0;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) = 0xB4;
            if (M2C_FIELD(hoist_D_80075AA8, s32 *, 0x14) & 1) {
                goto block_20;
            }
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 1;
        } else {
block_20:
            temp_v0_2 = M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) - 1;
            M2C_FIELD(hoist_D_80075AA8, s32 *, 0x1C) = temp_v0_2;
            if (temp_v0_2 < 0) {
                M2C_FIELD(hoist_D_80075AA8, s32 *, 0x18) = 0;
            }
        }
        if (D_80075AC0 == 1) {
            func_802690B4(var_a0, var_a1);
        }
    }
    return 1;
}
