extern struct { char pad[0x88]; int x; } gLevelGaugeState;
extern int D_80075B04;
int adjust_level_gauge_value(int a) {
    int v = gLevelGaugeState.x + a;
    gLevelGaugeState.x = v;
    if (v < 0) {
        a -= v;
        gLevelGaugeState.x = 0;
    } else if (v >= 1000) {
        a -= v - 999;
        gLevelGaugeState.x = 999;
    }
    if (a != 0) {
        D_80075B04 = 1;
    }
    return a;
}

