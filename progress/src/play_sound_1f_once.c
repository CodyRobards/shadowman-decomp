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

M2C_UNK send_audio_sound_request(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK set_flag(M2C_UNK);                     /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */

/**
 * Play sound 0x1F once only: if flag 0xA8 is not yet set, set it and queue the sound request
 * send_audio_sound_request(0xA, 0x1F, 1, 0x7F) (sound id 0x1F, volume 0x7F); later calls do nothing.
 * Called through a pointer/table (no direct callers known). Always returns 0.
 */
s32 play_sound_1f_once(void) {
    if (flag_is_set(0xA8) == 0) {
        set_flag(0xA8);
        send_audio_sound_request(0xA, 0x1F, 1, 0x7F);
    }
    return 0;
}

