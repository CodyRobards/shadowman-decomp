typedef struct { s16 id; u8 pad[1]; u8 flags; u8 rest[0x1C]; } Ent;
extern Ent gMenuEntries[];
extern u8 gMenuLevelModeMask;
void set_menu_level_mode(s32);

/**
 * Searches the 0x1E menu/level entries for entityId; if found, sets the menu level mode for it and
 * returns whether the entry's flags overlap the current level-mode mask. Returns 0 when no entry
 * matches. Used before restoring actor slots.
 */
s32 entity_is_available(s32 entityId) {
    s32 entryIndex;
    for (entryIndex = 0; entryIndex < 0x1E; entryIndex++) {
        if (gMenuEntries[entryIndex].id == entityId) {
            set_menu_level_mode(entityId);
            return (gMenuEntries[entryIndex].flags & gMenuLevelModeMask) != 0;
        }
    }
    return 0;
}

