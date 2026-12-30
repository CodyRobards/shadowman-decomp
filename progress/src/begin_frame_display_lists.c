/* One two-word display-list command. */
typedef struct { u32 w0; u32 w1; } GfxCmd;
/* The three display lists built for one framebuffer: layer 0 (512 commands)
 * followed by layers 1 and 2 (128 commands each). */
typedef struct { GfxCmd layer0[0x200]; GfxCmd layer1[0x80]; GfxCmd layer2[0x80]; u8 pad[0x88]; } FrameLists;
extern FrameLists gFrameDisplayLists[];
extern s32 gFrameBufferIndex;
extern u32 gFrameBuffers[];
extern u32 menuAssetBase;
extern s32 gPendingOtherModeLMask;
extern GfxCmd *gDisplayListLayer0End;
extern GfxCmd *gDisplayListPosLayer0;
extern GfxCmd *gDisplayListLayer0Start;
extern GfxCmd *gDisplayListLayer1End;
extern GfxCmd *gDisplayListPos;
extern GfxCmd *gDisplayListLayer1Start;
extern GfxCmd *gDisplayListLayer2End;
extern GfxCmd *gDisplayListPosLayer2;
extern GfxCmd *gDisplayListLayer2Start;

/* Write one display-list command at the cursor and advance it. */
#define GCMD(pkt, a, b) { GfxCmd *_g = (GfxCmd *)(pkt); _g->w0 = (a); _g->w1 = (u32)(b); }
/* Write the 0xE2 other-mode command, picking its second word by bit 0x40
 * of gPendingOtherModeLMask (the two layer modes this game switches between). */
#define RMODE(pkt, a, b) { if (gPendingOtherModeLMask & 0x40) { GCMD(pkt, 0xE200001C, a); } else { GCMD(pkt, 0xE200001C, b); } }

/**
 * Begin a frame's display lists. Called at the top of each frame, this
 * points the layer-0/1/2 cursors and their start/end globals at the current
 * framebuffer's lists in gFrameDisplayLists, then writes each list's opening
 * commands: layer 0 gets the frame-buffer and menu-asset addresses, and
 * layers 1 and 2 are terminated and given their other-mode setup.
 */
void begin_frame_display_lists(void)
{
    GfxCmd *layer1Start;
    GfxCmd *layer2Start;
    s32 frameBufferIndex = gFrameBufferIndex;

    gDisplayListPosLayer0 = gFrameDisplayLists[frameBufferIndex].layer0;
    layer1Start = gFrameDisplayLists[frameBufferIndex].layer1;
    gDisplayListLayer0Start = gDisplayListPosLayer0;
    gDisplayListLayer0End = gDisplayListPosLayer0 + 0x200;
    gDisplayListLayer1Start = layer1Start;
    gDisplayListLayer1End = layer1Start + 0x80;
    gDisplayListPos = layer1Start;
    gDisplayListPosLayer2 = (layer2Start = gFrameDisplayLists[frameBufferIndex].layer2);
    gDisplayListLayer2Start = layer2Start;
    gDisplayListLayer2End = layer2Start + 0x80;
    GCMD(gDisplayListPosLayer0++, 0xDB060000, 0);
    GCMD(gDisplayListPosLayer0++, 0xDB060004, gFrameBuffers[frameBufferIndex]);
    GCMD(gDisplayListPosLayer0++, 0xDB060008, menuAssetBase);
    GCMD(gDisplayListPosLayer0++, 0xE7000000, 0);
    GCMD(gDisplayListPos++, 0xE7000000, 0);
    GCMD(gDisplayListPos++, 0xE3001001, 0);
    RMODE(gDisplayListPos++, 0x504A50, 0x504240);
    GCMD(gDisplayListPos++, 0xE3001801, 0x80);
    GCMD(gDisplayListPosLayer2++, 0xE7000000, 0);
    RMODE(gDisplayListPosLayer2++, 0x553078, 0x553048);
}
