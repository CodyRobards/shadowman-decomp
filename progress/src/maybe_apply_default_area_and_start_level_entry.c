s32 check_and_start_level_entry(void);
extern u8 gLevelStartInfo[];
extern s32 gLevelId;
extern u8 gAreaId;
extern u8 gEffectState[];

/**
 * Called once from choose_area_and_start_level_entry when entering a level. If the effect/level state byte at
 * gEffectState+0x8C is 3, it loads that level's default area id (gLevelStartInfo[gLevelId*3+2]) into
 * gAreaId and advances the state byte to 2; then, if the state byte at gEffectState+6 is 0, it calls
 * check_and_start_level_entry to start the chosen entry for the area.
 */
void maybe_apply_default_area_and_start_level_entry(void) {
    u8 *effectState = gEffectState;
    if (effectState[0x8C] == 3) {
        gAreaId = gLevelStartInfo[gLevelId * 3 + 2];
        effectState[0x8C] = 2;
    }
    if (effectState[6] == 0) {
        check_and_start_level_entry();
    }
}

