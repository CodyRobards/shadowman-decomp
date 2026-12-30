extern struct { char pad[0x78]; int x; } gLevelGaugeState;
extern int D_80075AF4;
int func_80269EA4(int a) {
    int v = gLevelGaugeState.x + a;
    gLevelGaugeState.x = v;
    if (v < 0) {
        a -= v;
        gLevelGaugeState.x = 0;
    } else if (v > 10000) {
        a = (10000 - v) + a;
        gLevelGaugeState.x = 10000;
    }
    if (a != 0) {
        D_80075AF4 = 1;
    }
    return a;
}

