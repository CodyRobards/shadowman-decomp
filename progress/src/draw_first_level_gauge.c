typedef struct {
    f32 x, y;
    s32 pad[2];
    s32 *textureIds;
    s32 pad2[0x15];
    s32 alphaValue;
    s32 pad3[3];
    s32 previousGaugeValue;
    s32 currentGaugeValue;
} S75AA8_B;
typedef struct { char p0[0x3e]; s16 flashColor; char p40[0x1c0]; } E756A0;
extern S75AA8_B gLevelGaugeState;
extern E756A0 gLevelGaugeFrameBuffers[];
extern s32 gFrameBufferIndex;
extern f32 D_0020E1F8;
void queue_first_level_gauge_base_sprite_with_context(void);
void set_level_gauge_random_flash_color(void);
void draw_first_level_gauge1_segments(void);
void draw_level_gauge_value_spans(void);
void draw_level_gauge_segments(void);
void queue_scaled_centered_sprite(f32, f32, s32, s32, s32, E756A0 *, u8);

/**
 * Draws the first level-gauge HUD element (the full variant selected by
 * update_first_level_gauge): queues its base sprite, draws the three gauge
 * spans, clears the flash-colour cell of this framebuffer's gauge buffer,
 * and when the gauge has settled (current value nonzero and equal to the
 * previous value) sets that cell to a random flash colour. Finally it
 * queues the built gauge buffer as a centred 64x64 sprite with alpha from
 * alphaValue scaled by a ROM float constant. Always returns 1.
 */
s32 draw_first_level_gauge(void) {
    queue_first_level_gauge_base_sprite_with_context();
    draw_first_level_gauge1_segments();
    draw_level_gauge_value_spans();
    draw_level_gauge_segments();
    gLevelGaugeFrameBuffers[gFrameBufferIndex].flashColor = 0;
    if (gLevelGaugeState.currentGaugeValue != 0 && gLevelGaugeState.currentGaugeValue == gLevelGaugeState.previousGaugeValue) {
        set_level_gauge_random_flash_color();
    }
    queue_scaled_centered_sprite(gLevelGaugeState.x, gLevelGaugeState.y, 0x40, 0x40, gLevelGaugeState.textureIds[1] + 0x200, &gLevelGaugeFrameBuffers[gFrameBufferIndex], ({ f32 t = gLevelGaugeState.alphaValue * *(f32 *)0x20E1F8; f32 k = *(f32 *)0x20E1FC; u32 r; if (!(k <= t)) { r = (s32)t; } else { r = (s32)(t - k); r = r | 0x80000000; } r; }));
    return 1;
}
