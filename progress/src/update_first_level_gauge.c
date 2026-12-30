typedef struct { char pad0[0x14]; s32 f14; s32 f18; s32 f1C; char pad20[0x20]; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; } S8026;
extern S8026 gLevelGaugeState;
extern s32 gFirstGaugeMode;
s32 draw_first_level_gauge_alt(void);
s32 draw_first_level_gauge(void);

/**
 * Updates the first level-gauge HUD element (flags bit 1), called by update_level_gauges. When any of
 * the element's value slots is nonzero or the element is disabled in flags, the slots for the selected
 * variant are cleared, active is set and timer is reset to 180 frames; otherwise the timer counts down
 * and active clears when it expires. A NULL context selects slots value0-value2 and draw routine
 * draw_first_level_gauge_alt; a non-NULL context selects value0/1/3/4/5 and draw_first_level_gauge. The selected draw
 * routine runs when gFirstGaugeMode is 1. Always returns 1.
 */
s32 update_first_level_gauge(void *a0) {
    if (a0 == NULL) {
        S8026 *s = &gLevelGaugeState;
        if (s->f40 != 0 || s->f44 != 0 || s->f48 != 0 || !(s->f14 & 1)) {
            gLevelGaugeState.f40 = 0;
            gLevelGaugeState.f44 = 0;
            gLevelGaugeState.f48 = 0;
            gLevelGaugeState.f18 = 1;
            gLevelGaugeState.f1C = 0xB4;
            if (!(gLevelGaugeState.f14 & 1)) goto n;
        }
        gLevelGaugeState.f1C = gLevelGaugeState.f1C - 1;
        if (gLevelGaugeState.f1C < 0) gLevelGaugeState.f18 = 0;
        if (0) {
n:
            gLevelGaugeState.f18 = 1;
        }
        if (gFirstGaugeMode == 1) draw_first_level_gauge_alt();
    } else {
        S8026 *s = &gLevelGaugeState;
        if (s->f40 != 0 || s->f44 != 0 || s->f4C != 0 || s->f50 != 0 || s->f54 != 0 || !(s->f14 & 1)) {
            gLevelGaugeState.f40 = 0;
            gLevelGaugeState.f44 = 0;
            gLevelGaugeState.f4C = 0;
            gLevelGaugeState.f50 = 0;
            gLevelGaugeState.f54 = 0;
            gLevelGaugeState.f18 = 1;
            gLevelGaugeState.f1C = 0xB4;
            if (!(gLevelGaugeState.f14 & 1)) goto m;
        }
        gLevelGaugeState.f1C = gLevelGaugeState.f1C - 1;
        if (gLevelGaugeState.f1C < 0) gLevelGaugeState.f18 = 0;
        if (0) {
m:
            gLevelGaugeState.f18 = 1;
        }
        if (gFirstGaugeMode == 1) draw_first_level_gauge();
    }
    return 1;
}

