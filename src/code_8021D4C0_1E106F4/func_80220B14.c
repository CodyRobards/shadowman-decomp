#include "common.h"

typedef struct { u32 w0, w1; } Gfx20B14;
typedef struct {
    s16 x, y;
    s16 texWidth, texHeight;
    s16 width, height;
    s32 texture;
    s32 palette;
    u8 format, paletteType;
    u16 flags;
    u8 r, g, b, a;
} Sprite20B14;
typedef struct SpriteList20B14 {
    struct SpriteList20B14 *next;
    s16 unk04;
    s16 count;
    Sprite20B14 sprites[1];
} SpriteList20B14;

extern SpriteList20B14 *D_800569C0;
extern Gfx20B14 *D_80056998;
extern s32 D_800569CC;

Gfx20B14 *func_8021E344(s32);
Gfx20B14 *func_802203FC(Gfx20B14 *, Sprite20B14 *);
Gfx20B14 *func_802206D4(Gfx20B14 *, Sprite20B14 *);
Gfx20B14 *func_80220028(Gfx20B14 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

#define PKT(pkt, a, b) { Gfx20B14 *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
#define LOADTLUT(cnt, img) { \
    PKT(dl++, 0xFD100000, (u32)(img)); \
    PKT(dl++, 0xE8000000, 0); \
    PKT(dl++, 0xF5000100, 0x07000000); \
    PKT(dl++, 0xE6000000, 0); \
    PKT(dl++, 0xF0000000, 0x07000000 | ((cnt) << 14)); \
    PKT(dl++, 0xE7000000, 0); }
#define TLUTMODE(m) { PKT(dl++, 0xE7000000, 0); PKT(dl++, 0xE3001001, m); PKT(dl++, 0xE7000000, 0); }

void func_80220B14(void) {
    Gfx20B14 *dl;
    SpriteList20B14 *list;
    Sprite20B14 *sprite;
    s32 usePalette;
    s32 i;

    if (D_800569C0 == NULL) {
        return;
    }
    dl = func_8021E344(D_800569CC);
    if (dl == NULL) {
        return;
    }
    PKT(D_80056998++, 0xDE000000, (u32)dl);
    PKT(dl++, 0xE7000000, 0);
    PKT(dl++, 0xE200001C, 0x504240);
    PKT(dl++, 0xE3000C00, 0);
    usePalette = 0;
    for (list = D_800569C0; list != NULL; list = list->next) {
        sprite = list->sprites;
        for (i = 0; i < list->count; i++, sprite++) {
            if (sprite->palette != 0) {
                if (!usePalette) {
                    TLUTMODE(0x8000);
                    usePalette = 1;
                }
                if (sprite->paletteType == 0) {
                    LOADTLUT(15, sprite->palette);
                } else {
                    LOADTLUT(255, sprite->palette);
                }
            } else if (usePalette) {
                TLUTMODE(0);
                usePalette = 0;
            }
            PKT(dl++, 0xFA000000, ((u32)sprite->r << 24) | ((u32)sprite->g << 16) | ((u32)sprite->b << 8) | sprite->a);
            if (sprite->flags & 1) {
                if (sprite->flags & 2) {
                    dl = func_802206D4(dl, sprite);
                } else {
                    dl = func_802203FC(dl, sprite);
                }
            } else if (sprite->flags & 2) {
                s32 width = sprite->width;
                s32 texWidth = sprite->texWidth;
                s32 height = sprite->height;
                s32 texHeight = sprite->texHeight;
                dl = func_80220028(dl, sprite->paletteType, sprite->format, sprite->texture,
                                   width, sprite->height, sprite->x, sprite->y,
                                   sprite->x + sprite->texWidth, sprite->y + sprite->texHeight,
                                   (f32)width / texWidth, (f32)height / texHeight);
            } else {
                dl = func_80220028(dl, sprite->paletteType, sprite->format, sprite->texture,
                                   sprite->width, sprite->height, sprite->x, sprite->y,
                                   sprite->x + sprite->width, sprite->y + sprite->height, 1.0f, 1.0f);
            }
        }
    }
    if (usePalette) {
        TLUTMODE(0);
    }
    PKT(dl++, 0xDF000000, 0);
}
