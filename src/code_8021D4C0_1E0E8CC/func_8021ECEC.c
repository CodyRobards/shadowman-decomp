#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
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
        packed = (s32)(value - limit);
        packed = packed | 0x80000000U;
    }
    return packed;
}
#define RC(addr) (*(const f32 *)(addr))

RectGfx *func_8021ECEC(RectInput *in, RectGfx *gdl, f32 width, f32 height) {
    u32 red,green,blue; RectGfx *p, *q, *z;
    s16 dead_count_0;
    s16 dead_count_1;
    s16 dead_count_2;
    s16 dead_count_3;
    f32 s;
    f32 t;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 dsdx;
    f32 dtdy;
    u32 h;
u32 __repair_phase_h;
    u32 l_1;
    u32 l_2;
    u32 l_3;
u32 __repair_phase_l;
    f32 limit;
    f32 limit_entry_entry;
    u32 converted;
    dead_count_0 = 0;
    dead_count_1 = 0;
    dead_count_2 = 0;
    dead_count_3 = 0;
    s = 0.0f;
    t = 0.0f;
    x0 = in->x;
    y0 = in->y;
    x1 = in->x + in->width;
    y1 = in->y + in->height;
    dsdx = width / (x1 - x0);
    dtdy = height / (y1 - y0);
    if (x0 < 0.0f) {
        f32 r;
        do { do { do { r = -x0; } while (0); } while (0); } while (0);
        x0 = 0.0f;
        s = width * (r / (f32)in->width);
    }
    if (y0 < 0.0f) {
        f32 r;
        do { r = -y0; } while (0);
        y0 = 0.0f;
        t = height * (r / (f32)in->height);
    }
    {
        RectGfx *g;
        p = gdl++; q = gdl++; z = gdl++; g = p;
        do { g->w0 = 0xFA000000U;
        red=in->r; green=in->g; blue=in->b; } while(0); limit_entry_entry = RC(0x200080); g->w1 = red<<24 | green<<16 | blue<<8 | in->a;
    }
    {
        RectGfx *g;
        g = q;
        g->w0 = 0xEE000000U;
        g->w1 = (u32)in->depth << 16;
    }
    {
        u32 l_3_arm;
        u32 l_2_arm;
        u32 h_arm;
        RectGfx *g;
        g = z;
        
        if (!(limit_entry_entry <= x1)) {
            converted = (s32)x1;
        } else {
            converted = (s32)(x1 - limit_entry_entry); converted = converted | 0x80000000U;
            do
            {
              limit_entry_entry = RC(0x200084);
                dead_count_0++;
                dead_count_1++;
                dead_count_2++;
                dead_count_3++;
            }
            while (0);
        }
        h_arm = (converted & 0xFFF) << 12;
        l_1 = rect_float_to_u32(y1, limit_entry_entry) & 0xFFF;
        l_1 = (l_1 | 0xE4000000U); g->w0 = h_arm | l_1;
        limit = RC(0x200088);
        if (!(limit <= x0)) {
            converted = (s32)x0;
        } else {
            converted = (s32)(x0 - limit) | 0x80000000U;
            do
            {
              limit = RC(0x20008C);
            }
            while (0);
        }
        h_arm = (converted & 0xFFF) << 12;
        l_2_arm = rect_float_to_u32(y0, limit);
        l_3_arm = (l_2_arm & 0xFFF); g->w1 = h_arm | l_3_arm;
    }
    {
        RectGfx *g;
        g = gdl++;
        g->w0 = 0xE1000000U;
        h = rect_float_to_u32(s * RC(0x200090), RC(0x200094)) << 16;
        l_3 = rect_float_to_u32(t * RC(0x200098), RC(0x20009C));
        l_2 = (l_3 & 0xFFFF); g->w1 = h | l_2;
    }
    {
        RectGfx *g;
        g = gdl++;
        g->w0 = 0xF1000000U;
        __repair_phase_h = rect_float_to_u32(dsdx * RC(0x2000A0), RC(0x2000A4)) << 16;
        __repair_phase_l = rect_float_to_u32(dtdy * RC(0x2000A8), RC(0x2000AC)) & 0xFFFF;
        g->w1 = __repair_phase_h | __repair_phase_l;
    }
    {
        RectGfx *g;
        g = gdl++;
        g->w0 = 0xE0000000U;
        g->w1 = 0;
    }
    return gdl;
}

