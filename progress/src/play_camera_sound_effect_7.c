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

M2C_UNK play_sound(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK call_effect_channel_handler(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK gCameraPos;

/**
 * Plays positional sound 0xD0 at the camera position (gCameraPos, voiceMode 0), then invokes effect
 * channel 7's handler with argument 0x3E7 (999) via call_effect_channel_handler.
 * advance_triggered_object_to_state4 calls this for a triggered object whose id is not 0x160.
 */
void play_camera_sound_effect_7(void) {
    play_sound(0xD0, &gCameraPos, 0);
    call_effect_channel_handler(7, 0x3E7);
}

