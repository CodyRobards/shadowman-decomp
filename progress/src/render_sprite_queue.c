typedef struct { u32 w0, w1; } Gfx;

/* One queued sprite (0x1C bytes, carved out by alloc_sprite_record). */
typedef struct {
    s16 x, y;                /* screen position of the top-left corner */
    s16 width, height;       /* size to draw at when flags bit 2 is set */
    s16 texWidth, texHeight; /* texture size in texels */
    s32 texture;             /* texture image */
    s32 palette;             /* palette image, 0 = none */
    u8 fmt;                  /* pixel format (G_IM_FMT_*) */
    u8 siz;                  /* texel size (G_IM_SIZ_*); 0 = 4-bit, so a 16-entry palette */
    u16 flags;               /* 1 = split into TMEM-sized strips, 2 = draw at width x height */
    u8 r, g, b, a;           /* colour the texture is modulated with */
} Sprite;

/* Block of Sprite records handed out by alloc_sprite_record; one 0x1C08-byte buffer holds 0x100 of them. */
typedef struct SpriteList {
    struct SpriteList *next;
    s16 capacity;            /* records this block can hold */
    s16 count;               /* records used so far */
    Sprite sprites[1];
} SpriteList;

extern SpriteList *gSpriteListHead;
extern Gfx *gDisplayListPos;
extern s32 gSpriteDlWords;

Gfx *alloc_display_list(s32);
Gfx *draw_sprite_strips(Gfx *, Sprite *);
Gfx *draw_sprite_scaled_strips(Gfx *, Sprite *);
Gfx *draw_textured_rect(Gfx *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

#define PKT(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
#define LOADTLUT(cnt, img) { \
    PKT(dl++, 0xFD100000, (u32)(img)); \
    PKT(dl++, 0xE8000000, 0); \
    PKT(dl++, 0xF5000100, 0x07000000); \
    PKT(dl++, 0xE6000000, 0); \
    PKT(dl++, 0xF0000000, 0x07000000 | ((cnt) << 14)); \
    PKT(dl++, 0xE7000000, 0); }
#define TLUTMODE(m) { PKT(dl++, 0xE7000000, 0); PKT(dl++, 0xE3001001, m); PKT(dl++, 0xE7000000, 0); }

/**
 * Builds the display list for every sprite queued with queue_sprite(): allocates a
 * sub-list sized by gSpriteDlWords, branches to it from the current list, then walks
 * the queued records loading each palette and emitting the sprite's textured rectangle,
 * either in one call or split into TMEM-sized strips. Ends the sub-list with 0xDF.
 */
void render_sprite_queue(void) {
    Gfx *dl;
    SpriteList *list;
    Sprite *sprite;
    s32 paletteEnabled;
    s32 i;

    if (gSpriteListHead == NULL) {
        return;
    }
    dl = alloc_display_list(gSpriteDlWords);
    if (dl == NULL) {
        return;
    }
    PKT(gDisplayListPos++, 0xDE000000, (u32)(uintptr_t)dl);
    PKT(dl++, 0xE7000000, 0);
    PKT(dl++, 0xE200001C, 0x504240);
    PKT(dl++, 0xE3000C00, 0);
    paletteEnabled = 0;
    for (list = gSpriteListHead; list != NULL; list = list->next) {
        sprite = list->sprites;
        for (i = 0; i < list->count; i++, sprite++) {
            if (sprite->palette != 0) {
                if (!paletteEnabled) {
                    TLUTMODE(0x8000);
                    paletteEnabled = 1;
                }
                if (sprite->siz == 0) {
                    LOADTLUT(15, sprite->palette);
                } else {
                    LOADTLUT(255, sprite->palette);
                }
            } else if (paletteEnabled) {
                TLUTMODE(0);
                paletteEnabled = 0;
            }
            PKT(dl++, 0xFA000000, ((u32)sprite->r << 24) | ((u32)sprite->g << 16) | ((u32)sprite->b << 8) | sprite->a);
            if (sprite->flags & 1) {
                if (sprite->flags & 2) {
                    dl = draw_sprite_scaled_strips(dl, sprite);
                } else {
                    dl = draw_sprite_strips(dl, sprite);
                }
            } else if (sprite->flags & 2) {
                s32 texWidth = sprite->texWidth;
                s32 width = sprite->width;
                s32 texHeight = sprite->texHeight;
                s32 height = sprite->height;
                dl = draw_textured_rect(dl, sprite->siz, sprite->fmt, sprite->texture,
                                   texWidth, sprite->texHeight, sprite->x, sprite->y,
                                   sprite->x + sprite->width, sprite->y + sprite->height,
                                   (f32)texWidth / width, (f32)texHeight / height);
            } else {
                dl = draw_textured_rect(dl, sprite->siz, sprite->fmt, sprite->texture,
                                   sprite->texWidth, sprite->texHeight, sprite->x, sprite->y,
                                   sprite->x + sprite->texWidth, sprite->y + sprite->texHeight, 1.0f, 1.0f);
            }
        }
    }
    if (paletteEnabled) {
        TLUTMODE(0);
    }
    PKT(dl++, 0xDF000000, 0);
}
