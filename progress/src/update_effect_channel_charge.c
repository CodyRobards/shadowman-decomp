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

/**
 * Advances one effect channel (0 or 1) by a per-frame charge: the frame delta scaled by level-gauge
 * state value 3 and two ROM float constants, handed to effect handler 4 as an integer. When state
 * value 4 reaches the ROM float at 0x218804 and the channel has no effect selected yet, it first
 * initialises the channel with effect 1 and sets its flag to -1.
 */
void update_effect_channel_charge(s32 channel) {
    f32 chargeStep;

    chargeStep = gFrameDelta * ((f32) get_state_value(3) * *(f32 *)0x2187FC) * *(f32 *)0x218800;
    if ((*(f32 *)0x218804 <= (f32) get_state_value(4)) && (get_effect_index(channel) <= 0)) {
        init_effect_channel(channel, 1);
        set_effect_channel_flag(channel, -1);
    }
    call_effect_channel_handler(4, (s32) chargeStep);
}

