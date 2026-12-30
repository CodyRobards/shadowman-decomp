extern char gPaletteAnimState[];
extern char gPaletteIndexTable[];

void func_80241E6C(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        gPaletteIndexTable[i] = i;
        gPaletteAnimState[i + 0xC] = 2;
    }
}

