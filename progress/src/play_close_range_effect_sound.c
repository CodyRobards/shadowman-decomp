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
extern u16 gCameraMotionMode;
extern M2C_UNK gCameraPos;

/**
 * Called by update_and_draw_falling_effect when a falling effect lands close by: unless bit 4 of
 * gCameraMotionMode is set, plays sound 0xEC at the camera position (play_sound's listener-position
 * form) and notifies effect channel 5 with parameter 1000 via call_effect_channel_handler.
 */
void play_close_range_effect_sound(void) {
    if (!(gCameraMotionMode & 4)) {
        play_sound(0xEC, &gCameraPos, 0);
        call_effect_channel_handler(5, 0x3E8);
    }
}

