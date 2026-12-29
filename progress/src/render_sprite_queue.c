typedef struct { u32 w0, w1; } GfxCmd;
typedef struct {
    s16 x, y;
    s16 texWidth, texHeight;
    s16 width, height;
    s32 texture;
    s32 palette;
    u8 format, paletteType;
    u16 flags;
    u8 r, g, b, a;
} Sprite;
typedef struct SpriteList {
    struct SpriteList *next;
    s16 unk04;
    s16 count;
    Sprite sprites[1];
} SpriteList;

extern SpriteList *gSpriteListHead;
extern GfxCmd *gDisplayListPos;
extern s32 gSpriteDlWords;

GfxCmd *alloc_display_list(s32);
GfxCmd *draw_sprite_strips(GfxCmd *, Sprite *);
GfxCmd *draw_sprite_scaled_strips(GfxCmd *, Sprite *);
GfxCmd *draw_textured_rect(GfxCmd *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

#define PKT(pkt, a, b) { GfxCmd *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
#define LOADTLUT(cnt, img) { \
    PKT(dl++, 0xFD100000, (u32)(img)); \
    PKT(dl++, 0xE8000000, 0); \
    PKT(dl++, 0xF5000100, 0x07000000); \
    PKT(dl++, 0xE6000000, 0); \
    PKT(dl++, 0xF0000000, 0x07000000 | ((cnt) << 14)); \
    PKT(dl++, 0xE7000000, 0); }
#define TLUTMODE(m) { PKT(dl++, 0xE7000000, 0); PKT(dl++, 0xE3001001, m); PKT(dl++, 0xE7000000, 0); }

/**
 * Emits the display list that draws every sprite queued since the last frame: allocates a fresh
 * command buffer, links it onto gDisplayListPos, then walks gSpriteListHead emitting palette
 * (TLUT) setup when a sprite needs one, a primitive-colour command per sprite and either the
 * row-split sprite draws or a single textured rectangle.
 */
void render_sprite_queue(void) {
    GfxCmd *dl;
    SpriteList *list;
    Sprite *sprite;
    s32 usePalette;
    s32 i;

    if (gSpriteListHead == NULL) {
        return;
    }
    dl = alloc_display_list(gSpriteDlWords);
    if (dl == NULL) {
        return;
    }
    PKT(gDisplayListPos++, 0xDE000000, (u32)dl);
    PKT(dl++, 0xE7000000, 0);
    PKT(dl++, 0xE200001C, 0x504240);
    PKT(dl++, 0xE3000C00, 0);
    usePalette = 0;
    for (list = gSpriteListHead; list != NULL; list = list->next) {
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
                    dl = draw_sprite_scaled_strips(dl, sprite);
                } else {
                    dl = draw_sprite_strips(dl, sprite);
                }
            } else if (sprite->flags & 2) {
                s32 width = sprite->width;
                s32 texWidth = sprite->texWidth;
                s32 height = sprite->height;
                s32 texHeight = sprite->texHeight;
                dl = draw_textured_rect(dl, sprite->paletteType, sprite->format, sprite->texture,
                                   width, sprite->height, sprite->x, sprite->y,
                                   sprite->x + sprite->texWidth, sprite->y + sprite->texHeight,
                                   (f32)width / texWidth, (f32)height / texHeight);
            } else {
                dl = draw_textured_rect(dl, sprite->paletteType, sprite->format, sprite->texture,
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
