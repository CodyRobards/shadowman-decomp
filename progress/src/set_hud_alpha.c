s32 update_level_gauges(s16);
extern s16 D_00209890[];
extern s32 gLevelId;
extern s8 gLevelGaugeState[];

/**
 * Temporarily set the HUD/gauge alpha to the given byte, reset all five level-gauge slots to enabled
 * with value 0xB4, refresh the level gauges for the current level, then restore the previous alpha
 * byte. Called from draw_status_screen with a byte from the stack.
 */
void set_hud_alpha(s32 alpha) {
    s8 *gaugeState;
    u8 savedAlphaByte;

    gaugeState = gLevelGaugeState;
    savedAlphaByte = gaugeState[0x6B];
    *(s32 *)(gaugeState + 0x68) = alpha & 0xFF;
    *(s32 *)(gaugeState + 0x2C) = 0xB4;
    *(s32 *)(gaugeState + 0x34) = 0xB4;
    *(s32 *)(gaugeState + 0x24) = 0xB4;
    *(s32 *)(gaugeState + 0x3C) = 0xB4;
    *(s32 *)(gaugeState + 0x1C) = 0xB4;
    *(s32 *)(gaugeState + 0x28) = 1;
    *(s32 *)(gaugeState + 0x30) = 1;
    *(s32 *)(gaugeState + 0x20) = 1;
    *(s32 *)(gaugeState + 0x38) = 1;
    *(s32 *)(gaugeState + 0x18) = 1;
    update_level_gauges(D_00209890[gLevelId * 26 + 4]);
    *(s32 *)(gaugeState + 0x68) = savedAlphaByte & 0xFF;
}
