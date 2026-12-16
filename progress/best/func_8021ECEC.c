typedef struct {
    u32 w0;
    u32 w1;
} RectGfx;
typedef struct {
    u32 unused;
    s16 x, y;
    u16 depth;
    s16 width, height;
    u8 r, g, b, a;
} RectInput;

inline static u32 rect_float_to_u32(f32 value, f32 limit) {
    u32 packed;
    if (!(limit <= value)) {
        packed = (s32)value;
    } else {
        packed = (s32)(value - limit) | 0x80000000U;
    }
    return packed;
}
#define RC(addr) (*(const f32 *)(addr))

RectGfx *func_8021ECEC(RectInput *in, RectGfx *gdl, f32 width, f32 height) {
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 x0 = in->x;
    f32 y0 = in->y;
    f32 x1 = in->x + in->width;
    f32 y1 = in->y + in->height;
    f32 dsdx = width / (x1 - x0);
    f32 dtdy = height / (y1 - y0);
    u32 h, l;
    f32 limit;
f32 __repair_limit_1;
    f32 limit_entry;
    f32 limit_entry_entry;
    u32 converted;
    if (x0 < 0.0f) {
        f32 r = -x0;
        x0 = 0.0f;
        s = width * (r / (f32)in->width);
    }
    if (y0 < 0.0f) {
        f32 r = -y0;
        y0 = 0.0f;
        t = height * (r / (f32)in->height);
    }
    {
        RectGfx *g = gdl++;
        g->w0 = 0xFA000000U;
        g->w1 = ((u32)in->r << 24) | ((u32)in->g << 16) | ((u32)in->b << 8) | in->a;
    }
    {
        RectGfx *g = gdl++;
        g->w0 = 0xEE000000U;
        g->w1 = (u32)in->depth << 16;
    }
    {
        RectGfx *g = gdl++;
        limit_entry_entry = RC(0x200080);
        if (!(limit_entry_entry <= x1)) {
            converted = (s32)x1;
        } else {
            converted = (s32)(x1 - limit_entry_entry); converted = converted | 0x80000000U;
            do
            {
              limit_entry = RC(0x200084);
            }
            while (0);
        }
        h = (converted & 0xFFF) << 12;
        l = rect_float_to_u32(y1, limit_entry) & 0xFFF;
        g->w0 = h | (0xE4000000U | l);
        limit = RC(0x200088);
        if (!(limit <= x0)) {
            converted = (s32)x0;
        } else {
            converted = (s32)(x0 - limit) | 0x80000000U;
            do
            {
              __repair_limit_1 = RC(0x20008C);
            }
            while (0);
        }
        h = (converted & 0xFFF) << 12;
        l = rect_float_to_u32(y0, __repair_limit_1);
        g->w1 = h | (l & 0xFFF);
    }
    {
        RectGfx *g = gdl++;
        g->w0 = 0xE1000000U;
        h = rect_float_to_u32(s * RC(0x200090), RC(0x200094)) << 16;
        l = rect_float_to_u32(t * RC(0x200098), RC(0x20009C));
        g->w1 = h | (l & 0xFFFF);
    }
    {
        RectGfx *g = gdl++;
        g->w0 = 0xF1000000U;
        h = rect_float_to_u32(dsdx * RC(0x2000A0), RC(0x2000A4)) << 16;
        l = rect_float_to_u32(dtdy * RC(0x2000A8), RC(0x2000AC)) & 0xFFFF;
        g->w1 = h | l;
    }
    {
        RectGfx *g = gdl++;
        g->w0 = 0xE0000000U;
        g->w1 = 0;
    }
    return gdl;
}
