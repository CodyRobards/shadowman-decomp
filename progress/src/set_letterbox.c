typedef struct { u32 w0; u32 w1; } GfxCmd;
typedef struct { s16 vscale[4]; s16 vtrans[4]; } ViewportData;
extern GfxCmd *gDisplayListPosLayer0;
extern GfxCmd *gDisplayListPos;
extern GfxCmd *gDisplayListPosLayer2;
extern f32 screenScaleY;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gFrameBufferIndex;
extern ViewportData gViewport;
extern ViewportData D_80059820[];

#define gSPViewport(pkt, v) { GfxCmd *_g = (pkt); _g->w0 = 0xDC080008; _g->w1 = (u32)(v); }
#define gDPSetScissor(pkt, mode, ulx, uly, lrx, lry) { GfxCmd *_g = (pkt); \
    _g->w0 = 0xED000000 | (((s32)((f32)(ulx) * 4.0F) & 0xFFF) << 12) | ((s32)((f32)(uly) * 4.0F) & 0xFFF); \
    _g->w1 = ((mode) << 24) | (((s32)((f32)(lrx) * 4.0F) & 0xFFF) << 12) | ((s32)((f32)(lry) * 4.0F) & 0xFFF); }

void set_letterbox(s16 arg0, s16 arg1) {
    ViewportData *vp;
    s16 x; s32 y;
    s16 top, bottom;
    s32 width, height;
    ViewportData *tab;

    x = arg0 * screenScaleY; y = arg1 * screenScaleY; width = gScreenWidth; height = gScreenHeight; top = x - y; bottom = height - (x + y);
    gDPSetScissor(gDisplayListPosLayer0++, 0, 0, top, width, bottom);
    gDPSetScissor(gDisplayListPos++, 0, 0, top, width, bottom);
    gDPSetScissor(gDisplayListPosLayer2++, 0, 0, top, width, bottom);
    if (x == 0) {
        gSPViewport(gDisplayListPosLayer0++, &gViewport);
        gSPViewport(gDisplayListPos++, &gViewport);
        gSPViewport(gDisplayListPosLayer2++, &gViewport);
    } else {
        tab = D_80059820; vp = &tab[gFrameBufferIndex];
        vp->vscale[2] = 0x3FF;
        vp->vtrans[3] = 0;
        vp->vtrans[2] = 0;
        vp->vscale[3] = 0;
        vp->vscale[0] = width * 2;
        vp->vtrans[0] = width * 2;
        vp->vscale[1] = height * 2;
        vp->vtrans[1] = height * 2 + y * -2;
        gSPViewport(gDisplayListPosLayer0++, vp);
        gSPViewport(gDisplayListPos++, vp);
        gSPViewport(gDisplayListPosLayer2++, vp);
    }
}
