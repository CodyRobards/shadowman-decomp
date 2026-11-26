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

u64 func_801168A0(s32);                             /* extern */
s32 func_8011E050(u32, u32, M2C_UNK, M2C_UNK);      /* extern */
f32 func_8011E0A0();                   /* extern */
M2C_UNK func_802227F0(f32);                         /* extern */
extern u8 D_8002C270;
extern s32 D_800590D0;
extern u32 D_800590D4;

void func_802226C4(s32 arg0) {
    f32 var_fv0f;
    s32 temp_a0;
    s32 temp_a2;
    u32 temp_s0;
    u32 temp_s1;
    u32 temp_v1;
    u64 temp_ret;
    u64 temp_ret_2;

    temp_a0 = arg0 & 0xFF;
    if (temp_a0 != 1) {
        if (temp_a0 != 2) {
            return;
        }
        temp_ret = func_801168A0(temp_a0);
        temp_v1 = (u32) temp_ret;
        temp_s1 = temp_v1 - D_800590D4;
        temp_s0 = (temp_ret - D_800590D0) - (temp_v1 < (u32) D_800590D4);
        if (func_8011E050(temp_s0, temp_s1, 0, 0) > 0) {
            var_fv0f = func_8011E0A0(temp_s0, temp_s1);
        } else {
            temp_a2 = temp_s0 << 0x1F;
            var_fv0f = 2.0f * func_8011E0A0((temp_s0 & 0) | (temp_s0 >> 1), (temp_s1 & 1) | ((temp_s1 >> 1) | temp_a2), temp_a2);
        }
        if (((var_fv0f * *(f32 *)0x200170) < *(f32 *)0x200174) && (D_8002C270 != 0)) {
            func_802227F0(*(f32 *)0x200178);
        }
        return;
    }
    temp_ret_2 = func_801168A0(temp_a0);
    D_800590D0 = temp_ret_2;
    D_800590D4 = (u32) temp_ret_2;
}
