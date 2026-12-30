extern u16 gLevelGaugeFrameBuffers[][256];
extern s32 gFrameBufferIndex;

/**
 * Draws one coloured span of the level gauge into the current gauge
 * framebuffer row. Converts startValue/endValue on the 0..10000 gauge scale
 * to pixel offsets (adding a scroll offset derived from the ROM float
 * constants 0x20E27C/0x20E280, scaled by 1/10000 via 0x20E284, clamped to
 * spanWidth), then writes color into
 * gLevelGaugeFrameBuffers[gFrameBufferIndex][columnTable[i]] for each pixel
 * index i from start to end-1; columnTable maps a pixel index to a column
 * in the 256-wide framebuffer row. The absolute pool constants are kept
 * verbatim for the match. Called by the level-gauge segment/value-span
 * drawers, which pass spanWidth 10.0f.
 */
void draw_gauge_column_span(u8 *columnTable, f32 spanWidth, f32 startValue, f32 endValue, u16 color) {
    f32 scrollOffset, pixelPosition;
    s32 i, start, end;

    scrollOffset = *(f32 *)0x20E27C / spanWidth;
    if (*(f32 *)0x20E280 <= scrollOffset) {
        scrollOffset -= *(f32 *)0x20E280;
    } else {
        scrollOffset = 0.0f;
    }
    pixelPosition = (startValue + scrollOffset) * *(f32 *)0x20E284;
    pixelPosition *= spanWidth;
    if (spanWidth < pixelPosition) {
        pixelPosition = spanWidth;
    }
    start = pixelPosition;
    pixelPosition = (endValue + scrollOffset) * *(f32 *)0x20E284;
    pixelPosition *= spanWidth;
    if (spanWidth < pixelPosition) {
        pixelPosition = spanWidth;
    }
    end = pixelPosition;
    for (i = start; i < end; i++) {
        gLevelGaugeFrameBuffers[gFrameBufferIndex][columnTable[i]] = color;
    }
}
