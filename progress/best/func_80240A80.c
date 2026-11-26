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

s32 func_80240918(s32, s16);                        /* extern */
M2C_UNK func_80240BC4(u16, u16);                    /* extern */
extern void *D_8005E9F0;
extern void *D_80061A10;
extern M2C_UNK D_8006A510;

void func_80240A80(s16 arg0) {
    s16 var_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v1;

    if (M2C_FIELD(&D_8006A510, s32 *, 0x78) == 0) {
        if (arg0 < 0) {
            temp_s0 = M2C_FIELD(D_8005E9F0, s32 *, 8) + (~arg0 * 0x28);
            if (func_80240918(temp_s0 + 0xC, arg0) != 0) {
                func_80240BC4(M2C_FIELD(temp_s0, u16 *, 0), M2C_FIELD(temp_s0, u16 *, 2));
            }
        } else {
            temp_s0_2 = M2C_FIELD(D_8005E9F0, s32 *, 4) + (arg0 * 0x22);
            if (func_80240918(temp_s0_2 + 0xE, arg0) != 0) {
                temp_v1 = M2C_FIELD(D_80061A10, s32 *, 0x1C) + (M2C_FIELD(temp_s0_2, s16 *, 0) * 0x10);
                if (((M2C_FIELD(&D_8006A510, f32 *, 0) * M2C_FIELD(temp_v1, f32 *, 0)) + (M2C_FIELD(&D_8006A510, f32 *, 4) * M2C_FIELD(temp_v1, f32 *, 4)) + (M2C_FIELD(&D_8006A510, f32 *, 8) * M2C_FIELD(temp_v1, f32 *, 8)) + M2C_FIELD(temp_v1, f32 *, 0xC)) < 0.0f) {
                    func_80240A80(M2C_FIELD(temp_s0_2, s16 *, 4));
                    var_a0 = M2C_FIELD(temp_s0_2, s16 *, 2);
                } else {
                    func_80240A80(M2C_FIELD(temp_s0_2, s16 *, 2));
                    var_a0 = M2C_FIELD(temp_s0_2, s16 *, 4);
                }
                func_80240A80(var_a0);
            }
        }
    }
}
