extern s32 gCameraSlotCounter;
extern s32 gNextLevelId;
extern s32 gAmbientFx;
void start_screen_fade(s32, s16, s8, s8, s8);

/**
 * Finish setting up the new level's ambient effect.
 *
 * Called by update_underwater_fx_and_scene right after setup_level_scene.
 * Clears word 1 (the effect kind) of the 8-word gAmbientFx ambient record
 * that start_ambient_effect fills, copies the record's saved previous
 * value at word 7 back into gCameraSlotCounter, and — when the next level is
 * level 1 — starts the mode-1 fade-in over 0x32 frames.
 */
void reset_ambient_effect_after_level_setup(void) {
    s32 *ambientRecord = &gAmbientFx;
    ambientRecord[1] = 0;
    gCameraSlotCounter = ambientRecord[7];
    if (gNextLevelId == 1) {
        start_screen_fade(1, 0x32, 0, 0, 0);
    }
}
