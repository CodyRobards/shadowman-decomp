/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

s32 get_state_value(M2C_UNK);                         /* extern */
M2C_UNK call_effect_channel_handler(M2C_UNK, s32);                /* extern */
M2C_UNK init_effect_channel(s32, M2C_UNK);                /* extern */
M2C_UNK set_effect_channel_flag(s32, M2C_UNK);                /* extern */
s32 get_effect_index(s32);                             /* extern */
extern f32 gFrameDelta;

void update_effect_channel_charge(s32 arg0) {
    f32 temp_fs0;

    temp_fs0 = gFrameDelta * ((f32) get_state_value(3) * *(f32 *)0x2187FC) * *(f32 *)0x218800;
    if ((*(f32 *)0x218804 <= (f32) get_state_value(4)) && (get_effect_index(arg0) <= 0)) {
        init_effect_channel(arg0, 1);
        set_effect_channel_flag(arg0, -1);
    }
    call_effect_channel_handler(4, (s32) temp_fs0);
}

