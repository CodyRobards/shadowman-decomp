s32 stream_read_u32(s32);
void reset_palette_cycle_slots(void);
extern s32 gLevelStream;
extern PaletteCycleSlot gPaletteCycleSlots[8];

/**
 * Loads the eight palette-cycle slots from the level stream.
 *
 * Resets the palette animation and cycle slots to their defaults, skips
 * one stream word, then reads each slot's four bytes and its doubled
 * stream value. Called during level loading.
 */
void load_palette_cycle_slots(void) {
    PaletteCycleSlot *slot;
    s32 index;

    reset_palette_cycle_slots();
    stream_read_u32(gLevelStream);
    for (index = 0, slot = gPaletteCycleSlots; index < 8; index++, slot++) {
        slot->byte0 = stream_read_u32(gLevelStream);
        slot->byte1 = stream_read_u32(gLevelStream);
        slot->byte2 = stream_read_u32(gLevelStream);
        slot->byte3 = stream_read_u32(gLevelStream);
        slot->streamValue = stream_read_u32(gLevelStream) * 2;
    }
}
