typedef struct { char pad[4]; char *q; } Q;
typedef struct { f32 x, y; char pad[8]; Q *q; char pad2[0x54]; s32 alphaValue; } S;
extern S gLevelGaugeState;
extern s32 gFrameBufferIndex;
extern char gLevelGaugeFrameBuffers[];
void queue_first_level_gauge_base_sprite(void);
void draw_level_gauge_value_spans_alt(void);
void draw_first_level_gauge1_segments_alt(void);
void queue_scaled_centered_sprite(f32, f32, s32, s32, char *, char *, s32);

/**
 * Alternate (NULL-context) variant of draw_first_level_gauge, selected by
 * update_first_level_gauge: queues the base sprite (queue_first_level_gauge_base_sprite), draws
 * the gauge value spans (draw_level_gauge_value_spans_alt) and the alternate gauge1 segments,
 * then queues the built gauge buffer as a centred 64x64 sprite at the
 * gauge position, with alpha from alphaValue scaled by the ROM constant
 * at 0x20E1F0 (statement-expression conversion also used by
 * draw_first_level_gauge). Always returns 1.
 */
s32 draw_first_level_gauge_alt(void) {
    queue_first_level_gauge_base_sprite();
    draw_level_gauge_value_spans_alt();
    draw_first_level_gauge1_segments_alt();
    queue_scaled_centered_sprite(gLevelGaugeState.x, gLevelGaugeState.y, 0x40, 0x40, gLevelGaugeState.q->q + 0x200, gLevelGaugeFrameBuffers + (gFrameBufferIndex << 9),
        (u8)({ u32 a; if (!(*(f32 *)0x20E1F4 <= gLevelGaugeState.alphaValue * *(f32 *)0x20E1F0)) a = (s32)(gLevelGaugeState.alphaValue * *(f32 *)0x20E1F0); else a = (s32)(gLevelGaugeState.alphaValue * *(f32 *)0x20E1F0 - *(f32 *)0x20E1F4) | 0x80000000; a; }));
    return 1;
}
