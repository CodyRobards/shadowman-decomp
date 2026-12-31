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

void configure_screen_fade(s32 mode, f32 startValue, f32 endValue, s32 color);
extern f32 gDefaultFadeStart;
extern f32 gDefaultFadeEnd;
extern s32 gDefaultFadeColor;
extern s32 gActiveFadeMode;

/** Resets the screen fade to the defaults: clearing the active mode to -1
 *  forces configure_screen_fade to re-apply the default start/end/colour
 *  (mode 1 snaps the fade instead of animating it). Called when the
 *  transition/effect state is reset. */
void reset_active_screen_fade(void) {
    gActiveFadeMode = -1;
    configure_screen_fade(1, gDefaultFadeStart, gDefaultFadeEnd, gDefaultFadeColor);
}
