s32 save_current_camera_pointers_as_defaults();
s32 sweep_texture_slots();
s32 init_camera_for_new_scene();
s32 load_level_script_asset();
s32 resolve_anim_track_references();
s32 register_level_entry_slot_objects_in_texture_table();
extern s32 gCurrentActorIndex;
extern s32 D_80045B64[];
extern char gLevelArchive[];
extern s32 gLevelId;
extern s32 gBodyVariantMode;
extern void *D_8007C324;
extern s8 D_8007C328;
extern u16 gAssetId;
extern s32 gLevelEntryPending;
extern s32 gScriptActorEntries;
extern s32 D_8007DA70[];

/* One 0x14-byte entry in the current level's script table. */
typedef struct {
    s32 (*callback)(void *); /* +0x00: run first; must return 1 to proceed */
    u16 assetId;             /* +0x04: level script asset to load */
    u16 pad6;
    s32 pad8;
    s32 animTrackList;       /* +0x0C: pointer value consumed by resolve_anim_track_references */
    s32 pad16;
} LevelScriptEntry;

/**
 * Begin a level script entry (called with an entry index by state machines
 * and scene setup). Resets camera globals and pending entry state, looks
 * the entry up in the current level's table, publishes it, and runs its
 * callback. If the callback returns 1: clears the 0x14 entries in
 * D_8007DA70, loads the entry's script asset, attaches its anim tracks,
 * records the current actor index, initialises the camera for the new
 * scene and clears the pending flag. register_level_entry_slot_objects_in_texture_table always runs afterwards.
 */
void start_level_entry(s32 entryIndex) {
    LevelScriptEntry *entry;
    s32 (*entryCallback)(void *);
    s32 slot;
    s32 entriesBase;

    save_current_camera_pointers_as_defaults();
    sweep_texture_slots(0);
    gLevelEntryPending = 1;
    D_8007C328 = 0;
    if (entryIndex >= 0) {
        gBodyVariantMode = 1;
        entriesBase = D_80045B64[gLevelId];
        entry = (LevelScriptEntry *)(entryIndex * sizeof(LevelScriptEntry) + entriesBase);
        entryCallback = (s32 (*)(void *))entry->callback;
        gScriptActorEntries = entriesBase;
        if (entryCallback != NULL) {
            gAssetId = entry->assetId;
            D_8007C324 = entry;
            if (entryCallback(entry) == 1) {
                slot = 0x13;
                do {
                    D_8007DA70[slot] = 0;
                    slot--;
                } while (slot >= 0);
                if (load_level_script_asset(gLevelArchive, (s16)gAssetId) != 0) {
                    if (((LevelScriptEntry *)(entryIndex * sizeof(LevelScriptEntry) + gScriptActorEntries))->animTrackList != 0) {
                        resolve_anim_track_references(((LevelScriptEntry *)(entryIndex * sizeof(LevelScriptEntry) + gScriptActorEntries))->animTrackList);
                    }
                    gCurrentActorIndex = entryIndex;
                    init_camera_for_new_scene();
                    gLevelEntryPending = 0;
                }
                register_level_entry_slot_objects_in_texture_table();
            }
        }
    }
}
