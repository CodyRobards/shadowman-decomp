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

M2C_UNK func_80223F4C(void *, s32);                 /* extern */
M2C_UNK func_80224240(void *, s32);                 /* extern */
M2C_UNK func_802245B8(void *);                      /* extern */
s32 func_802249B0(void *, M2C_UNK, u16, s32);       /* extern */
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;

void func_802244AC(void *arg0, s32 arg1) {
    f32 temp_fv0;
    s16 temp_v1;
    s16 var_a0;
    s32 temp_v0_2;
    s32 var_s0;
    void *temp_a1;
    void *temp_v0;

    var_s0 = arg1;
    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 0x64);
    if (D_8002C1B0 != 0) {
        if (M2C_FIELD(temp_a1, s32 *, 0x3C) & 0x7F) {
            func_802245B8(temp_a1);
            return;
        }
        if ((u16) M2C_FIELD(temp_a1, s32 *, 0x3C) & 4) {
            func_80223F4C(arg0, var_s0 & 0xFF);
            return;
        }
        var_a0 = 0;
        __repair_rows: {
            temp_v0 = D_8005EA2C + ((s32) (var_a0 << 0x10) >> 0xE);
            temp_v1 = var_a0 + 1;
            temp_fv0 = M2C_FIELD(temp_v0, f32 *, 0x3C) * *(f32 *)0x200190;
            var_a0 = temp_v1;
            M2C_FIELD(temp_v0, f32 *, 0x3C) = temp_fv0;
        }
if (temp_v1 < 0xC) goto __repair_rows;
        temp_v0_2 = func_802249B0(temp_a1, 0, M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x64), u16 *, 0x32), var_s0 & 0xFF);
        if (temp_v0_2 == 1) {
            var_s0 = 0;
            goto block_13;
        }
        if (temp_v0_2 != 0) {
            if (temp_v0_2 == 2) {
                var_s0 = 1;
block_13:
            }
            func_80224240(arg0, var_s0 & 0xFF);
        }
    }
}
