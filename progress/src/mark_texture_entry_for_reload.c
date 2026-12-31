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
extern u8 gPaletteIndexTable[];
extern TextureBankEntry *gTextureEntries;

/** Bit set on a texture-bank entry when its animation mode is loaded from the level. */
#define TEXTURE_ENTRY_ANIM_MODE_SET 0x800000

/**
 * Puts texture/palette entry 0xA6 into its animated state, as the level
 * triggers that call this (fire_timed_level_trigger, load_level) require:
 * palette index 0xA5 is remapped to 0xA6 in gPaletteIndexTable, entry
 * 0xA6's palette-animation mode is set to 1, and its texture-bank entry
 * is flagged with TEXTURE_ENTRY_ANIM_MODE_SET.
 */
void mark_texture_entry_for_reload(void) {
    gPaletteIndexTable[0xA5] = 0xA6;
    gPaletteAnimState.animMode[0xA6] = 1;
    gTextureEntries[0xA6].flags |= TEXTURE_ENTRY_ANIM_MODE_SET;
}
