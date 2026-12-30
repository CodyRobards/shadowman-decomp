typedef struct { u32 w0; u32 w1; } RectGfx;
typedef struct { u32 unused; s16 x, y; u16 depth; s16 width, height; u8 r, g, b, a; } RectInput;
#define SL(v, s, w) ((u32) (((u32) (v) & ((1 << (w)) - 1)) << (s)))

/* Appends the display-list commands for one textured rectangle described by
 * `in` to `gdl` and returns the next free command slot. It emits the
 * primitive colour (0xFA) and depth (0xEE) first, then the texture rectangle
 * (0xE4, right/bottom in w0, left/top in w1), the tile start (0xE1) and tile
 * scale (0xF1), and a closing 0xE0 command. A rectangle starting off-screen
 * to the left/top is clamped to zero and the cut-off part is carried into
 * the tile start s/t; width/height are the source image size used for the
 * dsdx/dtdy texture scale. */
RectGfx *emit_textured_rect(RectInput *in, RectGfx *gdl, f32 width, f32 height) {
    f32 texS = 0.0f;
    f32 texT = 0.0f;
    f32 left = in->x;
    f32 top = in->y;
    f32 right = in->x + in->width;
    f32 bottom = in->y + in->height;
    f32 dsdx = width / (right - left);
    f32 dtdy = height / (bottom - top);
    if (left < 0.0f) {
        f32 r = -left;
        left = 0.0f;
        texS = width * (r / in->width);
    }
    if (top < 0.0f) {
        f32 r = -top;
        top = 0.0f;
        texT = height * (r / in->height);
    }
    /* primitive colour: RGBA bytes in w1 */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xFA, 24, 8) | SL(0, 8, 8) | SL(0, 0, 8); _g->w1 = SL(in->r, 24, 8) | SL(in->g, 16, 8) | SL(in->b, 8, 8) | SL(in->a, 0, 8); }
    /* depth: 16-bit depth in the high half of w1 */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xEE, 24, 8); _g->w1 = SL(in->depth, 16, 16) | SL(0, 0, 16); }
    /* texture rectangle: right/bottom in w0, left/top in w1 */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE4, 24, 8) | SL(right, 12, 12) | SL(bottom, 0, 12); _g->w1 = SL(0, 24, 3) | SL(left, 12, 12) | SL(top, 0, 12); }
    /* tile start: s in the high half of w1, t in the low half, in 32nds */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE1, 24, 8); _g->w1 = SL(texS * 32.0f, 16, 16) | SL(texT * 32.0f, 0, 16); }
    /* tile scale: dsdx in the high half of w1, dtdy in the low half, x4096 */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xF1, 24, 8); _g->w1 = SL(dsdx * 4096.0f, 16, 16) | SL(dtdy * 4096.0f, 0, 16); }
    /* closing command */
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE0, 24, 8); _g->w1 = 0; }
    return gdl;
}
