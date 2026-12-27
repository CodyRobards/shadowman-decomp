#include "common.h"

typedef struct { u32 w0; u32 w1; } RectGfx;
typedef struct { u32 unused; s16 x, y; u16 depth; s16 width, height; u8 r, g, b, a; } RectInput;
#define SL(v, s, w) ((u32) (((u32) (v) & ((1 << (w)) - 1)) << (s)))
RectGfx *func_8021ECEC(RectInput *in, RectGfx *gdl, f32 width, f32 height) {
    f32 s = 0.0f; f32 t = 0.0f;
    f32 x0 = in->x;
    f32 y0 = in->y;
    f32 x1 = in->x + in->width;
    f32 y1 = in->y + in->height;
    f32 dsdx = width / (x1 - x0);
    f32 dtdy = height / (y1 - y0);
    if (x0 < 0.0f) {
        f32 r = -x0;
        x0 = 0.0f;
        s = width * (r / in->width);
    }
    if (y0 < 0.0f) {
        f32 r = -y0;
        y0 = 0.0f;
        t = height * (r / in->height);
    }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xFA, 24, 8) | SL(0, 8, 8) | SL(0, 0, 8); _g->w1 = SL(in->r, 24, 8) | SL(in->g, 16, 8) | SL(in->b, 8, 8) | SL(in->a, 0, 8); }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xEE, 24, 8); _g->w1 = SL(in->depth, 16, 16) | SL(0, 0, 16); }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE4, 24, 8) | SL(x1, 12, 12) | SL(y1, 0, 12); _g->w1 = SL(0, 24, 3) | SL(x0, 12, 12) | SL(y0, 0, 12); }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE1, 24, 8); _g->w1 = SL(s * 32.0f, 16, 16) | SL(t * 32.0f, 0, 16); }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xF1, 24, 8); _g->w1 = SL(dsdx * 4096.0f, 16, 16) | SL(dtdy * 4096.0f, 0, 16); }
    { RectGfx *_g = gdl++; _g->w0 = SL(0xE0, 24, 8); _g->w1 = 0; }
    return gdl;
}
