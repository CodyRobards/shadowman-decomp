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
extern ViewportData gFrameBufferViewports[];

#define gSPViewport(pkt, v) { GfxCmd *_g = (pkt); _g->w0 = 0xDC080008; _g->w1 = (u32)(uintptr_t)(v); }
#define gDPSetScissor(pkt, mode, ulx, uly, lrx, lry) { GfxCmd *_g = (pkt); \
    _g->w0 = 0xED000000 | (((s32)((f32)(ulx) * 4.0F) & 0xFFF) << 12) | ((s32)((f32)(uly) * 4.0F) & 0xFFF); \
    _g->w1 = ((mode) << 24) | (((s32)((f32)(lrx) * 4.0F) & 0xFFF) << 12) | ((s32)((f32)(lry) * 4.0F) & 0xFFF); }

/**
 * Applies letterbox bars for this frame: sets the scissor on all three display-list layers so only a
 * centred (optionally vertically shifted) band of the screen is visible, and emits a viewport matching
 * that band — the default viewport when there is no letterboxing, otherwise a per-framebuffer viewport
 * written into gFrameBufferViewports.
 */
void set_letterbox(s16 letterboxHalfY, s16 verticalShiftY) {
    ViewportData *vp;
    s16 halfLetterboxPx; s32 shiftPx;
    s16 top, bottom;
    s32 width, height;
    ViewportData *frameBufferViewports;

    halfLetterboxPx = letterboxHalfY * screenScaleY; shiftPx = verticalShiftY * screenScaleY; width = gScreenWidth; height = gScreenHeight; top = halfLetterboxPx - shiftPx; bottom = height - (halfLetterboxPx + shiftPx);
    gDPSetScissor(gDisplayListPosLayer0++, 0, 0, top, width, bottom);
    gDPSetScissor(gDisplayListPos++, 0, 0, top, width, bottom);
    gDPSetScissor(gDisplayListPosLayer2++, 0, 0, top, width, bottom);
    if (halfLetterboxPx == 0) {
        gSPViewport(gDisplayListPosLayer0++, &gViewport);
        gSPViewport(gDisplayListPos++, &gViewport);
        gSPViewport(gDisplayListPosLayer2++, &gViewport);
    } else {
        frameBufferViewports = gFrameBufferViewports; vp = &frameBufferViewports[gFrameBufferIndex];
        vp->vscale[2] = 0x3FF;
        vp->vtrans[3] = 0;
        vp->vtrans[2] = 0;
        vp->vscale[3] = 0;
        vp->vscale[0] = width * 2;
        vp->vtrans[0] = width * 2;
        vp->vscale[1] = height * 2;
        vp->vtrans[1] = height * 2 + shiftPx * -2;
        gSPViewport(gDisplayListPosLayer0++, vp);
        gSPViewport(gDisplayListPos++, vp);
        gSPViewport(gDisplayListPosLayer2++, vp);
    }
}
