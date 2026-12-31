extern s32 sound_effect_suppression_active();
extern struct { s32 pad0[4]; s32 flag4; s32 pad5[10]; s32 field3C; } gScriptBusyFlags;

/**
 * Clears script busy flag 4 (gScriptBusyFlags index 4) when it is set:
 * only while flag 4 is 1, the companion word at +0x3C (index 15) is
 * -1, and sound-effect suppression is inactive. Called each frame by
 * update_and_check_busy_flags, which reports the script queue idle
 * only once every busy flag is clear.
 */
void clear_busy_flag4_when_ready(void) {
    if (gScriptBusyFlags.flag4 == 1 && gScriptBusyFlags.field3C == -1 && sound_effect_suppression_active() == 0) {
        gScriptBusyFlags.flag4 = 0;
    }
}
