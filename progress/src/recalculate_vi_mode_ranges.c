typedef union { s32 word; struct { s16 lo, hi; } halves; } ViRange;
typedef struct { u8 pad[0xA]; s16 x, y, z, w; } ViewportOffsets;
typedef struct {
    u8 pad0[8];
    s32 width;
    u8 padC[0x10];
    ViRange depth;
    s32 depthScale;
    u8 pad24[4];
    s32 unk28;
    ViRange scale0;
    ViRange range0;
    u8 pad34[8];
    s32 unk3C;
    ViRange scale1;
    ViRange range1;
} ViModeRanges;
extern u16 gScreenWidth, gScreenHeight;
extern ViModeRanges *gCurrentViMode;
extern ViewportOffsets gViewportConfig;

/**
 * Recalculates the current VI mode's display/depth ranges for the screen
 * size: combines the four caller offsets with the interpolated viewport
 * config, shifts the depth range (by the negated x/z offsets) and the two
 * scale ranges (by the negated y/w offsets), then derives the vertical
 * scale from the screen height and the depth scale from the screen width,
 * clamping each range's high end so it never exceeds its old value.
 * Called by set_video_mode with all-zero offsets after a mode change.
 */
void recalculate_vi_mode_ranges(s32 xOffset, s32 yOffset, s32 zOffset, s32 wOffset)
{
    ViRange ranges[2], oldRanges[2];
    ViRange depthRange, oldDepthRange, scale;
    s32 depthScale, height, width;
    ViModeRanges *viMode = gCurrentViMode;

    xOffset = -(xOffset + gViewportConfig.x);
    zOffset = -(zOffset + gViewportConfig.z);
    depthRange = viMode->depth;
    oldDepthRange = depthRange;
    oldRanges[0] = ranges[0] = viMode->range0;
    yOffset = -(yOffset + gViewportConfig.y);
    wOffset = -(wOffset + gViewportConfig.w);
    width = gScreenWidth;
    height = gScreenHeight;
    oldRanges[1] = ranges[1] = viMode->range1;
    scale = viMode->scale0;
    depthRange.halves.lo = oldDepthRange.halves.lo + zOffset / 2 - xOffset;
    depthRange.halves.hi = oldDepthRange.halves.hi - zOffset * 2 - xOffset;
    ranges[0].halves.lo = oldRanges[0].halves.lo + wOffset / 2 - yOffset;
    ranges[0].halves.hi = oldRanges[0].halves.hi - wOffset * 2 - yOffset;
    ranges[1].halves.lo = oldRanges[1].halves.lo + wOffset / 2 - yOffset;
    ranges[1].halves.hi = oldRanges[1].halves.hi - wOffset * 2 - yOffset;
    scale.halves.hi = ((height - 6) << 11) / (ranges[0].halves.hi - ranges[0].halves.lo);
    ranges[0].halves.hi -= 3;
    ranges[1].halves.hi -= 3;
    depthScale = (width << 10) / (depthRange.halves.hi - depthRange.halves.lo);
    if (ranges[0].halves.hi > oldRanges[0].halves.hi) ranges[0].halves.hi = oldRanges[0].halves.hi;
    if (ranges[1].halves.hi > oldRanges[1].halves.hi) ranges[1].halves.hi = oldRanges[1].halves.hi;
    if (depthRange.halves.hi > oldDepthRange.halves.hi) depthRange.halves.hi = oldDepthRange.halves.hi;
    viMode->scale0 = scale;
    viMode->scale1 = scale;
    viMode->range0 = ranges[0];
    viMode->range1 = ranges[1];
    viMode->unk28 = 0;
    viMode->unk3C = width * 2;
    viMode->width = width;
    viMode->depthScale = depthScale;
    viMode->depth = depthRange;
}
