extern int gLevelGaugeState[];
void set_level_gauge_flag(int a, int b) {
    if (b) gLevelGaugeState[5] |= a;
    else gLevelGaugeState[5] &= ~a;
}

