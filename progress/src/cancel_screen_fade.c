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

extern ScreenFadeState gScreenFadeState;

/**
 * Cancels any screen fade in progress: forces the fade state to mode 2
 * (idle, which update_screen_fade_state skips), sets the frame counter to
 * -1 and clears the fade colour to black, so no translucent overlay is
 * drawn from the next frame on.
 */
void cancel_screen_fade(void) {
    gScreenFadeState.mode = 2;
    gScreenFadeState.remaining = -1;
    gScreenFadeState.red = 0;
    gScreenFadeState.green = 0;
    gScreenFadeState.blue = 0;
}
