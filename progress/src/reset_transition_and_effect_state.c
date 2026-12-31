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

M2C_UNK reset_asset_cache_list();                            /* extern */
M2C_UNK reset_effect_color_tables();                            /* extern */
M2C_UNK reset_palette_cycle_slots();                            /* extern */
M2C_UNK set_word_8006A980(M2C_UNK);                     /* extern */
M2C_UNK reset_active_screen_fade();                            /* extern */
extern s32 gCurrentLevel;
extern s32 gMaxVertexRange;
extern s32 gTransitionPositions;
extern s32 gTransitionPoints;
extern s32 gRequestedFadeMode;

/**
 * Resets the level/transition state for a fresh game mode (called from
 * init_game_mode): clears the current level, requested fade mode and the
 * transition point/position counters, restores the default vertex range
 * (0x136), empties the asset-cache list, resets the palette-cycle slots
 * and effect colour tables, clears the fade-block word at 0x8006A980 via
 * its setter, and resets the active screen fade to the defaults.
 */
void reset_transition_and_effect_state(void) {
    gCurrentLevel = 0;
    gMaxVertexRange = 0x136;
    gRequestedFadeMode = 0;
    gTransitionPoints = 0;
    gTransitionPositions = 0;
    reset_asset_cache_list();
    reset_palette_cycle_slots();
    reset_effect_color_tables();
    set_word_8006A980(0);
    reset_active_screen_fade();
}
