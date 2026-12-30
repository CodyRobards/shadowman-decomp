extern struct { char pad[0x78]; int max; int x; } gLevelGaugeState;
extern int D_80075AF8;
int func_80269EF8(int a) {
    int v = gLevelGaugeState.x + a;
    gLevelGaugeState.x = v;
    if (v < 0) {
        a -= v;
        gLevelGaugeState.x = 0;
    } else if (v > gLevelGaugeState.max) {
        a -= v - gLevelGaugeState.max;
        gLevelGaugeState.x = gLevelGaugeState.max;
    }
    if (a != 0) {
        D_80075AF8 = 1;
    }
    return a;
}

