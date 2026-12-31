extern char gPaletteAnimState[];
extern char gPaletteIndexTable[];

/**
 * Resets the palette animation tables to their defaults: gPaletteIndexTable becomes the identity map
 * (entry i = i for all 256 entries) and the byte at gPaletteAnimState+0xC+i is set to 2 for each
 * entry. Called by reset_palette_cycle_slots before the cycle slots are cleared and reloaded from the
 * level stream.
 */
void reset_palette_index_tables(void) {
    s32 index;
    for (index = 0; index < 0x100; index++) {
        gPaletteIndexTable[index] = index;
        gPaletteAnimState[index + 0xC] = 2;
    }
}

