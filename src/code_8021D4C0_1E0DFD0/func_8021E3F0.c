#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct {
    u32 w0;
    u32 w1;
} GfxWords;

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

#define CMD(pkt, a, b)            \
    {                             \
        GfxWords *_g = (pkt)++;   \
        _g->w0 = (a);             \
        _g->w1 = (b);             \
    }

#define LOAD_TEX(pkt, fmt, siz, lsiz, imgw, line, img, lrs, lrt)                                         \
    CMD(pkt, SHL(0xFD, 24, 8) | SHL(fmt, 21, 3) | SHL(lsiz, 19, 2) | SHL((imgw) - 1, 0, 12), (u32)(img)); \
    CMD(pkt, SHL(0xF5, 24, 8) | SHL(fmt, 21, 3) | SHL(lsiz, 19, 2) | SHL(line, 9, 9) | SHL(0, 0, 9),     \
        SHL(7, 24, 3));                                                                                    \
    CMD(pkt, SHL(0xE6, 24, 8), 0);                                                                         \
    CMD(pkt, SHL(0xF4, 24, 8) | SHL(0, 12, 12) | SHL(0, 0, 12),                                           \
        SHL(7, 24, 3) | SHL(lrs, 12, 12) | SHL((lrt) << 2, 0, 12));                                       \
    CMD(pkt, SHL(0xE7, 24, 8), 0);                                                                         \
    CMD(pkt, SHL(0xF5, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL(line, 9, 9) | SHL(0, 0, 9), 0);   \
    CMD(pkt, SHL(0xF2, 24, 8) | SHL(0, 12, 12) | SHL(0, 0, 12),                                           \
        SHL(0, 24, 3) | SHL(((width) - 1) << 2, 12, 12) | SHL((lrt) << 2, 0, 12));

GfxWords *func_8021E3F0(GfxWords *gdl, u8 siz, s32 fmt, void *img, s16 width, s16 height)
{
    switch (siz) {
    case 0:
        LOAD_TEX(gdl, fmt, 0, 1, width >> 1, ((width >> 1) + 7) >> 3, img, (width - 1) << 1, height - 1);
        break;
    case 1:
        LOAD_TEX(gdl, fmt, 1, 1, width, (width + 7) >> 3, img, (width - 1) << 2, height - 1);
        break;
    case 2:
        LOAD_TEX(gdl, fmt, 2, 2, width, (width * 2 + 7) >> 3, img, (width - 1) << 2, height - 1);
        break;
    case 3:
        LOAD_TEX(gdl, fmt, 3, 3, width, (width * 2 + 7) >> 3, img, (width - 1) << 2, height - 1);
        break;
    }
    return gdl;
}

