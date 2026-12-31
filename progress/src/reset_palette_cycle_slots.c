extern PaletteCycleSlot gPaletteCycleSlots[8];
void reset_palette_index_tables(void);

/**
 * Restores the palette animation defaults: rebuilds the identity index
 * table (reset_palette_index_tables), then for each of the 8 cycle slots
 * clears byte0, field06 and field0A and sets field08 to 1. A following
 * load (load_palette_cycle_slots) overwrites the slots from the level
 * stream, keeping these runtime defaults where the stream gives none.
 */
void reset_palette_cycle_slots(void) {
    int i;
    reset_palette_index_tables();
    for (i = 0; i < 8; i++) {
        gPaletteCycleSlots[i].byte0 = 0;
        gPaletteCycleSlots[i].field06 = 0;
        gPaletteCycleSlots[i].field08 = 1;
        gPaletteCycleSlots[i].field0A = 0;
    }
}
