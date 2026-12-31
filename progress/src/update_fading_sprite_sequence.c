typedef struct { s16 id; s16 w; u8 h; u8 x; u8 y; u8 pad; } Entry;
typedef struct { u8 pad0[0x36]; u16 flags; } Obj;
extern const Entry gSpriteShowEntries[];
extern f32 screenScaleX;
extern f32 screenScaleY;
extern s32 D_8000030C;
extern u32 gRamSize;
extern s8 gSpriteShowActive;
extern u8 gSpriteShowIndex;
extern u16 gSpriteShowFrame;
extern s32 gSpriteShowTexture;
extern u8 gMenuArchive[];
extern s32 gPadPressed;
s32 load_texture_asset(void *, s32);
void mem_block_free(s32);
void mark_object_finished(void *);
void queue_sprite(s16, s16, s16, s16, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);

/**
 * Runs one frame of the fading sprite slideshow (unless the object's 0x80 finished flag is set): loads
 * the current entry's texture on first use, queues the sprite at its scaled size/position with alpha
 * ramping up over frames 0-30, holding at 255 (skippable to the fade-out with buttons 0x9000), then
 * fading out after frame 210 of 240. At frame 240 it frees the texture and advances to the next entry,
 * deactivating and marking the object finished when the table's id -1 terminator is reached.
 */
void update_fading_sprite_sequence(Obj *obj) {
    u8 alpha;

    if (!(obj->flags & 0x80)) {
        if (gSpriteShowTexture == 0) {
            gSpriteShowTexture = load_texture_asset(gMenuArchive, gSpriteShowEntries[gSpriteShowIndex].id);
            gSpriteShowFrame = 0;
        }
        if (++gSpriteShowFrame < 30) {
            alpha = gSpriteShowFrame * 8.5f;
        } else if (gSpriteShowFrame > 210.0f) {
            alpha = 255.0f - (gSpriteShowFrame - 210.0f) * 8.5f;
        } else {
            if (D_8000030C == 1 && (gPadPressed & 0x9000)) {
                gSpriteShowFrame = 0xD1;
            }
            alpha = 0xFF;
        }
        queue_sprite(gSpriteShowEntries[gSpriteShowIndex].x, gSpriteShowEntries[gSpriteShowIndex].y,
                      gSpriteShowEntries[gSpriteShowIndex].w * screenScaleX, gSpriteShowEntries[gSpriteShowIndex].h * screenScaleY,
                      gSpriteShowEntries[gSpriteShowIndex].w, gSpriteShowEntries[gSpriteShowIndex].h, gSpriteShowTexture, 0, 0, 2, 0xFF, 0xFF, 0xFF, alpha);
        if (gSpriteShowFrame >= 240.0f) {
            mem_block_free(gSpriteShowTexture);
            gSpriteShowTexture = 0;
            gSpriteShowIndex++;
            if (gSpriteShowEntries[gSpriteShowIndex].id == -1) {
                gSpriteShowActive = 0;
                mark_object_finished(obj);
            } else if (gSpriteShowIndex == 1 && gRamSize <= 0x400000) {
                gSpriteShowIndex++;
            }
        }
    }
}
