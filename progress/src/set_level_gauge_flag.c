typedef struct LevelGaugeStateInit {
    f32 x;
    f32 y;
    s32 field_08;
    s32 *menuAsset0;
    s32 *textureIds;
    s32 flags;
} LevelGaugeStateInit;

extern LevelGaugeStateInit gLevelGaugeState;

/**
 * Sets or clears a level-gauge display flag bit according to enabled.
 */
void set_level_gauge_flag(s32 flagBit, s32 enabled) {
    if (enabled) {
        gLevelGaugeState.flags |= flagBit;
    } else {
        gLevelGaugeState.flags &= ~flagBit;
    }
}
