extern int gLevelGaugeState[];
void init_level_gauge_values(void) {
    gLevelGaugeState[0x6C/4] = 0x1388;
    gLevelGaugeState[0x70/4] = 0x1388;
    gLevelGaugeState[0x74/4] = 0x2710;
    gLevelGaugeState[0x78/4] = 0;
    gLevelGaugeState[0x7C/4] = 0;
    gLevelGaugeState[0x80/4] = 0;
    gLevelGaugeState[0x88/4] = 0;
    gLevelGaugeState[0x84/4] = 0;
    gLevelGaugeState[0x90/4] = 0;
    gLevelGaugeState[0x8C/4] = 0;
}

