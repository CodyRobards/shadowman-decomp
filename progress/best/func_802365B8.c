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

M2C_UNK *func_801043F8(M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
extern M2C_UNK D_80061990;
extern M2C_UNK *D_80061994;
extern M2C_UNK D_800619B0;

M2C_UNK *func_802365B8(s32 arg0, s16 arg1, M2C_UNK (*arg2)(M2C_UNK *)) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    M2C_UNK *var_v0;
    s32 var_v1;

    var_v1 = 0;
    var_s0 = D_80061994;
    if (var_s0 != &D_800619B0) {
loop_2:
        if ((M2C_FIELD(var_s0, s32 *, 0xC) == arg2) && (M2C_FIELD(var_s0, s32 *, 0x10) == arg0)) {
            if (M2C_FIELD(var_s0, s16 *, 0x14) == arg1) {
                var_v1 = 1;
            } else {
                goto block_7;
            }
        } else {
block_7:
            var_s0 = M2C_FIELD(var_s0, M2C_UNK **, 4);
            if (var_s0 != &D_800619B0) {
                goto loop_2;
            }
        }
    }
    if (var_v1 == 0) {
        var_s0 = &D_80061990;
    }
    if (var_v1 != 1) {
        temp_v0 = func_801043F8(0x18, 2, 0);
        var_v0 = NULL;
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, M2C_UNK **, 0) = var_s0;
            M2C_FIELD(temp_v0, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(var_s0, M2C_UNK **, 4);
            *M2C_FIELD(var_s0, M2C_UNK **, 4) = temp_v0;
            M2C_FIELD(var_s0, M2C_UNK **, 4) = temp_v0;
            M2C_FIELD(temp_v0, s32 *, 0x10) = arg0;
            M2C_FIELD(temp_v0, s16 *, 0x14) = arg1;
            M2C_FIELD(temp_v0, M2C_UNK (**)(M2C_UNK *), 0xC) = arg2;
            M2C_FIELD(temp_v0, s16 *, 0x16) = 1;
            if (arg2 != NULL) {
                arg2(temp_v0);
            }
            var_v0 = temp_v0;
        }
        return var_v0;
    }
    M2C_FIELD(var_s0, u16 *, 0x16) = (u16) (M2C_FIELD(var_s0, u16 *, 0x16) + 1);
    return var_s0;
}
