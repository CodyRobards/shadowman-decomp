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

extern s32 D_800458F0;

/**
 * Clear the shared effect/overlay flag word D_800458F0 and return 1.
 * That flag gates the fullscreen overlay sprite and effect-overlay
 * rendering in update_frame_phase2, suppresses sounds/effects while
 * set, and hides the level gauges; clearing it re-enables them. Called
 * by load_level after the sound points and active model are loaded
 * (the result is dropped, as with reload_current_scene, which clears
 * the same word on a scene reload). The flag's address name is kept:
 * 53 functions use it across subsystems and its exact meaning was not
 * pinned by earlier agents.
 */
s32 clear_effect_overlay_flag(void) {
    D_800458F0 = 0;
    return 1;
}
