typedef struct { char pad0[0x14]; s32 f14; char pad18[0x20]; s32 f38; s32 f3C; char pad40[0x20]; s32 f60; } S8026b;
extern S8026b gLevelGaugeState;
extern void draw_first_level_gauge_value(s32);

s32 update_fifth_level_gauge_timer(s32 a0) {
    S8026b *s = &gLevelGaugeState;
    if (s->f60 != 0 || !(s->f14 & 2)) {
        s->f38 = 1;
        s->f60 = 0;
        s->f3C = 0xB4;
        if (s->f14 & 2) goto l;
    } else {
    l:
        gLevelGaugeState.f3C = gLevelGaugeState.f3C - 1;
        if (gLevelGaugeState.f3C < 0) gLevelGaugeState.f38 = 0;
    }
    if (gLevelGaugeState.f38 == 1) draw_first_level_gauge_value(a0);
    return gLevelGaugeState.f38;
}

