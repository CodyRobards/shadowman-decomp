typedef struct {
    u8 active;
    u8 lo;
    u8 hi;
    u8 mode;   /* 0 = rotate through the range, otherwise ping-pong */
    s16 rate;
    s16 timer;
    s16 increasing; /* 1 = pos stepping up, 0 = stepping down */
    s16 pos;
} PalCycle;

typedef struct {
    s16 angle;
    f32 phaseX;
    f32 phaseY;
} PalAnimState;

extern PalCycle gPaletteCycleSlots[8];
extern u8 gPaletteIndexTable[];
extern s32 gFrameTicks;
extern PalAnimState gPaletteAnimState;
extern f32 gFrameDelta;

/**
 * Steps every active palette-cycling slot once per frame tick: when a slot's
 * timer expires it rewrites its lo..hi entries in gPaletteIndexTable, either
 * rotating the indices through the range (mode 0) or ping-ponging them back
 * and forth. Also advances the palette-animation angle/phases.
 */
void update_palette_cycling(void) {
    s32 slot, tick, entry, span, offset;
    PalCycle *cycle = gPaletteCycleSlots;

    for (slot = 0; slot < 8; cycle++, slot++) {
        for (tick = gFrameTicks; tick != 0; tick--) {
            if (!cycle->active) continue;
            if (cycle->timer-- >= 0) continue;
            cycle->timer = cycle->rate;
            if (cycle->mode == 0) {
                span = cycle->hi - cycle->lo + 1;
                cycle->pos++;
                for (entry = 0; entry < span; entry++) {
                    gPaletteIndexTable[entry + cycle->lo] = cycle->lo + (entry + cycle->pos) % span;
                }
            } else {
                span = cycle->hi - cycle->lo;
                if (cycle->increasing != 0) {
                    cycle->pos++;
                    if (cycle->pos >= span) cycle->increasing = 0;
                } else {
                    cycle->pos--;
                    if (cycle->pos <= 0) cycle->increasing = 1;
                }
                for (entry = 0; entry <= span; entry++) {
                    offset = cycle->pos + entry;
                    if (offset > span) offset = span - (offset - span);
                    gPaletteIndexTable[entry + cycle->lo] = cycle->lo + offset;
                }
            }
        }
    }
    gPaletteAnimState.angle -= gFrameTicks * 8;
    if (gPaletteAnimState.angle < 0) gPaletteAnimState.angle += 0x1000;
    gPaletteAnimState.phaseX += gFrameDelta * *(f32 *)0x2027B0;
    gPaletteAnimState.phaseY += gFrameDelta * *(f32 *)0x2027B4;
}
