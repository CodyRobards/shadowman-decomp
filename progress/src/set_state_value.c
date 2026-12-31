extern f32 D_80030F10;
extern s16 gGauge2Red;
extern s16 gGauge2Green;
extern s16 gGauge2Blue;
extern f32 gSpritePulseTimer;
extern char gLevelGaugeState[];
extern s32 gLevelGaugeStateChangedFlag;

/* Writes newValue to word 27 of gauge-state entry stateIndex (read back by get_state_value), sets the sprite pulse timer from a ROM constant (different value when the stored value actually changes), marks word 19 of the gauge state dirty, and forces gauge 2's colour to magenta (red+blue, no green). The timer/gauge constants at 0x20E1E4-0x20E1EC are in an unloaded segment, so they stay as absolute addresses. */ void set_state_value(s32 stateIndex, s32 newValue) {
    char *stateBase = gLevelGaugeState;
    s32 *stateEntry = (s32 *)(stateBase + stateIndex * 4);
    if (stateEntry[27] == newValue) {
        gSpritePulseTimer = *(f32 *)0x20E1E4;
    } else {
        stateEntry[27] = newValue;
        gSpritePulseTimer = *(f32 *)0x20E1E8;
    }
    gLevelGaugeStateChangedFlag = 1;
    gGauge2Red = 0xFF;
    D_80030F10 = *(f32 *)0x20E1EC;
    gGauge2Green = 0;
    gGauge2Blue = 0xFF;
}

