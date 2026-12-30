typedef struct { u8 pad[0x90]; s32 v; } S;
typedef struct { s32 a[3]; } V;
extern S gLevelGaugeState;
extern s32 D_80075B0C;
extern V D_20E26C;
s32 count_menu_entries(s32);

s32 func_8026A098(s32 a0) {
    V arr;
    s32 v;
    s32 t;
    arr = D_20E26C;
    v = gLevelGaugeState.v + a0;
    gLevelGaugeState.v = v;
    if (v < 0) {
        a0 -= v;
        gLevelGaugeState.v = 0;
    } else {
        t = arr.a[count_menu_entries(1)];
        if (t < gLevelGaugeState.v) {
            a0 -= gLevelGaugeState.v - t;
            gLevelGaugeState.v = t;
        }
    }
    if (a0 != 0) {
        D_80075B0C = 1;
    }
    return a0;
}

