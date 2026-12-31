extern struct { char pad[0x74]; int x; } gLevelGaugeState;
extern int gGauge74ChangedFlag;
int add_to_gauge_value74_clamped(int a) {
    int v = gLevelGaugeState.x + a;
    gLevelGaugeState.x = v;
    if (v < 0) {
        a -= v;
        gLevelGaugeState.x = 0;
    } else if (v > 10000) {
        a = (10000 - v) + (a);
        gLevelGaugeState.x = 10000;
    }
    if (a != 0) {
        gGauge74ChangedFlag = 1;
    }
    return a;
}

