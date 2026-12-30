typedef struct { u32 w0; u32 w1; } Gfx;
extern s32 gSystemFlags;
extern u8 D_8002C1BD;
extern Gfx *gDisplayListPos;
extern s32 gActiveFadeMode;
extern u8 gFreezeUpdates;

#define PUSH(a, b) { Gfx *g = gDisplayListPos++; g->w0 = (a); g->w1 = (b); }

void func_802428D8(void) {
    if (D_8002C1BD != 0 && !(gActiveFadeMode & 1) && (gSystemFlags & 0x40) && gFreezeUpdates == 0) {
        D_8002C1BD = 0;
        PUSH(0xE7000000, 0);
        PUSH(0xE3000A01, 0);
        PUSH(0xE200001C, 0x504A50);
        PUSH(0xFC121824, 0xFF33FFFF);
        PUSH(0xD9FEFFFF, 0);
        PUSH(0xE7000000, 0);
    }
}

