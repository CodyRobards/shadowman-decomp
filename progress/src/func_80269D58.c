extern struct { char pad[0x6C]; int x; } gLevelGaugeState;
extern float gSpritePulseTimer;
extern int D_80075AE8;
int func_80269D58(int a) {
    if (a < 0) {
        a = 0;
    } else {
        int v = gLevelGaugeState.x + a;
        gLevelGaugeState.x = v;
        gSpritePulseTimer = *(f32 *)0x20E254;
        if (v > 10000) {
            a -= v - 10000;
            gLevelGaugeState.x = 10000;
        }
    }
    if (a != 0) {
        D_80075AE8 = 1;
    }
    return a;
}

