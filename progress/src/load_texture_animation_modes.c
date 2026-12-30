typedef struct {
    s16 angle;
    char pad02[2];
    f32 phaseX;
    f32 phaseY;
    u8 animMode[256];
} PaletteAnimState;

typedef struct {
    s32 flags;
    char pad04[0xC];
} TextureBankEntry;

extern PaletteAnimState gPaletteAnimState;
extern TextureBankEntry *gTextureEntries;
u8 stream_read_u8(s32);
s32 stream_read_s16(s32);

/** Bit set on a texture-bank entry when its animation mode is loaded from the level. */
#define TEXTURE_ENTRY_ANIM_MODE_SET 0x800000

/**
 * Loads per-texture animation modes from a level stream (the "STXT" chunk):
 * reads a count, then that many (texture index, mode) pairs. Each mode byte
 * goes into the palette-animation state at +0xC (all default to 2 at startup;
 * 0 and 1 select the animated-UV behaviours), and the matching texture-bank
 * entry is flagged with TEXTURE_ENTRY_ANIM_MODE_SET.
 */
void load_texture_animation_modes(s32 stream) {
    u16 entryCount;
    u8 textureIndex;

    entryCount = stream_read_s16(stream);
    while (entryCount--) {
        textureIndex = stream_read_u8(stream);
        gPaletteAnimState.animMode[textureIndex] = stream_read_u8(stream);
        gTextureEntries[textureIndex].flags |= TEXTURE_ENTRY_ANIM_MODE_SET;
    }
}
