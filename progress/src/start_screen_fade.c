s32 unpack_archive_entry_sync(s32, s32, s32 *, s32 *);
s32 asset_length(s32 *, s32);
s32 free_texture_heap_slots_for_owner(s32);
s32 alloc_zeroed_memory(s32);
extern s32 gMenuArchive;
extern s32 gEntryUnpackReplyQueue;
extern s32 gScreenFadeState;

/**
 * Starts a screen fade by filling gScreenFadeState: mode and requestedMode get mode, hold/trigger are
 * set to 4/2, remaining and duration both get duration, and red/green/blue get the fade colour. Modes
 * 4 and 5 need the fade image (menu archive entry 0x3A), which is allocated and unpacked if not
 * already loaded; for any other mode a loaded fade image is freed instead. Modes >= 7 are ignored.
 */
void start_screen_fade(s32 mode, s16 duration, s8 red, s8 green, s8 blue) {
    s8 v;
    if (mode < 7U) {
        (*(u8 *)((s8 *)&gScreenFadeState + 0)) = mode;
        (*(s8 *)((s8 *)&gScreenFadeState + 5)) = 4;
        (*(s8 *)((s8 *)&gScreenFadeState + 6)) = 2;
        (*(u8 *)((s8 *)&gScreenFadeState + 1)) = mode;
        (*(s16 *)((s8 *)&gScreenFadeState + 0xA)) = duration;
        (*(s16 *)((s8 *)&gScreenFadeState + 8)) = duration;
        (*(s8 *)((s8 *)&gScreenFadeState + 2)) = red;
        (*(s8 *)((s8 *)&gScreenFadeState + 3)) = green;
        (*(s8 *)((s8 *)&gScreenFadeState + 4)) = blue;
        if ((u32) (mode - 4) < 2U) {
            if ((*(s32 *)((s8 *)&gScreenFadeState + 0xC)) == 0) {
                s32 t = alloc_zeroed_memory(asset_length(&gMenuArchive, 0x3A));
                (*(s32 *)((s8 *)&gScreenFadeState + 0xC)) = t;
                unpack_archive_entry_sync(0x3A, t, &gMenuArchive, &gEntryUnpackReplyQueue);
            }
        } else if ((*(s32 *)((s8 *)&gScreenFadeState + 0xC)) != 0) {
            free_texture_heap_slots_for_owner((*(s32 *)((s8 *)&gScreenFadeState + 0xC)));
            (*(s32 *)((s8 *)&gScreenFadeState + 0xC)) = 0;
        }
    }
}
