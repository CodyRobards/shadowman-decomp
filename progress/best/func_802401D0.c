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

M2C_UNK func_8024059C(s32, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_80240A80(M2C_UNK);                     /* extern */
M2C_UNK func_802412CC();                            /* extern */
M2C_UNK func_80241838(s32, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_80241A24(M2C_UNK *);                   /* extern */
extern void *D_8005E9EC;
extern s32 D_8005E9F0;
extern void *D_80061A10;
extern M2C_UNK D_8006A510;
extern s32 D_8006A588;
extern s32 D_8006A5B4;
extern s32 D_8006A5B8;
extern M2C_UNK D_8006A5C0;
extern f32 D_8006A6DC;

f32 func_802401D0(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    M2C_UNK *var_a0;
    M2C_UNK *var_v0;
    M2C_UNK *var_v0_2;
    M2C_UNK *var_v1;
    f32 var_fv0;
    void *temp_a0;

    D_8006A5B8 += 1;
    temp_a0 = M2C_FIELD(D_8005E9EC, M2C_UNK **, 0x64);
    D_80061A10 = temp_a0;
    D_8005E9F0 = M2C_FIELD(D_8005E9EC, s32 *, 0x6C);
    if ((temp_a0 == NULL) || (M2C_FIELD(temp_a0, u8 *, 0x3E) != 2)) {
        D_8006A588 = 0;
        return 0.0f;
    }
    if (D_8006A5B4 & 1) {
        func_80241838(arg0, arg1, arg2, &D_8006A510);
        var_fv0 = 0.0f;
        if (M2C_FIELD(&D_8006A510, f32 *, 0x58) != 0.0f) {
            func_80240A80(0);
            func_80241A24(&D_8006A510);
            var_v0 = &D_8006A5C0;
            var_a0 = &D_8006A510;
            __repair_rows: {
                M2C_FIELD(var_v0, s32 *, 0) = (s32) M2C_FIELD(var_a0, s32 *, 0);
                M2C_FIELD(var_v0, s32 *, 4) = (s32) M2C_FIELD(var_a0, s32 *, 4);
                M2C_FIELD(var_v0, s32 *, 8) = (s32) M2C_FIELD(var_a0, s32 *, 8);
                M2C_FIELD(var_v0, s32 *, 0xC) = (s32) M2C_FIELD(var_a0, s32 *, 0xC);
                var_a0 += 0x10;
                var_v0 += 0x10;
            }
if (var_a0 != (&D_8006A510 + 0xA0)) goto __repair_rows;
            goto block_7;
        }
    } else {
block_7:
        if (D_8006A5B4 & 2) {
            func_8024059C(arg0, arg1, arg2, &D_8006A510);
            var_fv0 = 0.0f;
            if (M2C_FIELD(&D_8006A510, f32 *, 0x58) != 0.0f) {
                func_802412CC();
                goto block_10;
            }
        } else {
block_10:
            if ((D_8006A5B4 & 3) == 3) {
                if (M2C_FIELD(&D_8006A5C0, f32 *, 0x7C) < D_8006A6DC) {
                    var_v1 = &D_8006A510;
                    var_v0_2 = &D_8006A5C0;
                    do {
                        M2C_FIELD(var_v1, s32 *, 0) = (s32) M2C_FIELD(var_v0_2, s32 *, 0);
                        M2C_FIELD(var_v1, s32 *, 4) = (s32) M2C_FIELD(var_v0_2, s32 *, 4);
                        M2C_FIELD(var_v1, s32 *, 8) = (s32) M2C_FIELD(var_v0_2, s32 *, 8);
                        M2C_FIELD(var_v1, s32 *, 0xC) = (s32) M2C_FIELD(var_v0_2, s32 *, 0xC);
                        var_v0_2 += 0x10;
                        var_v1 += 0x10;
                    } while (var_v0_2 != (&D_8006A5C0 + 0xA0));
                }
            }
            var_fv0 = 0.0f;
            if (M2C_FIELD(&D_8006A510, f32 *, 0x7C) != M2C_FIELD(&D_8006A510, f32 *, 0x64)) {
                var_fv0 = M2C_FIELD(&D_8006A510, f32 *, 0x7C);
            }
        }
    }
    return var_fv0;
}
