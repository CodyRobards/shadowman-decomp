extern char gPaletteAnimState[];
extern char gPaletteIndexTable[];

void reset_palette_index_tables(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        gPaletteIndexTable[i] = i;
        gPaletteAnimState[i + 0xC] = 2;
    }
}

