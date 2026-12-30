s32 randomNext();
extern u8 gPaletteIndexTable[];

void func_8024F740(void) {
    u8 *p = gPaletteIndexTable;
    p[0x20] = ((randomNext() & 0x3F) == 0x2A) ? 0x20 : 0xCD;
}

