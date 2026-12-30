typedef struct { u32 w0; u32 w1; } Gwords;
typedef union { Gwords words; long long force; } Gfx;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern Gfx *gDisplayListPosLayer0;
extern s32 gPendingOtherModeLMask;

#define gCmd(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (a); _g->words.w1 = (b); }
#define gDPSetCImg(pkt, width, img) gCmd(pkt, 0xFF100000 | (((width) - 1) & 0xFFF), img)
#define gDPFillRect(pkt, ulx, uly, lrx, lry) gCmd(pkt, 0xF6000000 | (((lrx) & 0x3FF) << 14) | (((lry) & 0x3FF) << 2), (((ulx) & 0x3FF) << 14) | (((uly) & 0x3FF) << 2))

void func_80222A14(void)
{
    gCmd(gDisplayListPosLayer0++, 0xE3000A01, 0x300000);
    if (gPendingOtherModeLMask & 0x40) {
        gCmd(gDisplayListPosLayer0++, 0xFE000000, 0x02000000);
        gCmd(gDisplayListPosLayer0++, 0xF7000000, 0xFFFCFFFC);
        gDPSetCImg(gDisplayListPosLayer0++, gScreenWidth, 0x02000000);
        gDPFillRect(gDisplayListPosLayer0++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
        gCmd(gDisplayListPosLayer0++, 0xE7000000, 0);
    }
    gDPSetCImg(gDisplayListPosLayer0++, gScreenWidth, 0x01000000);
    if (!(gPendingOtherModeLMask & 0x80)) {
        gCmd(gDisplayListPosLayer0++, 0xF7000000, 0x10001);
        gDPFillRect(gDisplayListPosLayer0++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
    }
    gCmd(gDisplayListPosLayer0++, 0xE7000000, 0);
}
