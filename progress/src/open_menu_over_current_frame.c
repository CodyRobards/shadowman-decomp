typedef struct { s32 a, b, c, d, e; } Blk5;
typedef struct { s32 pad[3]; s32 w; } DB68;
typedef struct { u8 pad0[0xD2]; u16 flags; } Ent8A;
typedef struct { s32 pad; Ent8A *ent; } Mid8A;
typedef struct { s32 pad; Mid8A *mid; } Root8A;
s32 asset_length(void *, s32);
void wait_pi_dma_done(void);
void flush_menu_backdrop_cache(void);
void open_menu_screen(void *);
Root8A *load_and_fixup_asset(void *, s32, Blk5 *);
void send_channel_stop_message(void);
void receive_reply_is_zero(void *);
void load_relocated_archive_entry(void *, s32, s32);
void sweep_texture_slots(s32);
s32 alloc_zeroed_memory(s32);
void invoke_callback_on_flagged_objects(s32, s32, void *);
s32 flag_is_set(s32);
extern Blk5 D_201424;
extern u8 D_109620[];
extern u8 D_228904[];
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern u16 *gFrameBuffers[];
extern u16 *menuAssetBase;
extern s8 gCurrentViewChanged;
extern s32 gFrameBufferIndex;
extern s32 gDefaultListHead;
extern u8 gGameArchive[];
extern u8 gMenuArchive[];
extern s8 gUnderwaterSound;
extern void *gCurrentView;
extern u8 gSavedSceneObjectId;
extern s32 gIconIds;
extern Root8A *gMenuAssetRoot;
extern void *gPreviousView;
extern u8 gSceneObjectId;
extern DB68 D_8007DB68;
extern u8 gSaveMenuState[];

/**
 * Opens the menu over a copy of the current frame: copies the other framebuffer into the menu backdrop
 * (setting bit 0 of each pixel), loads menu asset variant 1 with the ROM relocation bases (falling
 * back to a default asset pointer if the load returns NULL), enters the menu for that asset, loads the
 * icon table (asset 4) into fresh zeroed memory, and sets flag 0x80 on the menu entry if game flag
 * 0xA3 is set.
 */
void open_menu_over_current_frame(void) {
    Blk5 relocBases;
    u16 *backdropPixels;
    u16 *framePixels;
    s32 pixelIndex;

    relocBases = D_201424;
    sweep_texture_slots(0);
    D_8007DB68.w &= ~0x7F00;
    invoke_callback_on_flagged_objects(gDefaultListHead, 0x10, D_109620);
    wait_pi_dma_done();
    gUnderwaterSound = 0;
    receive_reply_is_zero(gSaveMenuState);
    send_channel_stop_message();
    backdropPixels = menuAssetBase;
    framePixels = gFrameBuffers[(gFrameBufferIndex + 1) % 2];
    for (pixelIndex = 0; pixelIndex < gScreenWidth * gScreenHeight; pixelIndex++) {
        *backdropPixels++ = *framePixels++ | 1;
    }
    gCurrentViewChanged = 1;
    gCurrentView = D_228904;
    flush_menu_backdrop_cache();
    gMenuAssetRoot = load_and_fixup_asset(gGameArchive, 1, &relocBases);
    if (gMenuAssetRoot == NULL) {
        gCurrentViewChanged = 1;
        gCurrentView = gPreviousView;
    }
    open_menu_screen(gMenuAssetRoot->mid);
    gSavedSceneObjectId = gSceneObjectId;
    gIconIds = alloc_zeroed_memory(asset_length(gMenuArchive, 4));
    load_relocated_archive_entry(gMenuArchive, 4, gIconIds);
    if (flag_is_set(0xA3) != 0) {
        gMenuAssetRoot->mid->ent->flags |= 0x80;
    }
}
