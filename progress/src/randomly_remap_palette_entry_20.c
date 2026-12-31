s32 random_next();
extern u8 gPaletteIndexTable[];

/**
 * Rolls random_next() & 0x3F and sets palette index-table entry 0x20 to 0x20 (its identity value) when
 * the roll is exactly 0x2A, otherwise to 0xCD — so the entry is remapped to 0xCD in 63 of 64 cases. No
 * direct callers are known; it is reached through a pointer or table.
 */
void randomly_remap_palette_entry_20(void) {
    u8 *paletteIndexTable = gPaletteIndexTable;
    paletteIndexTable[0x20] = ((random_next() & 0x3F) == 0x2A) ? 0x20 : 0xCD;
}

