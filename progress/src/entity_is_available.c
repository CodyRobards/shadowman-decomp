typedef struct { s16 id; u8 pad[1]; u8 flags; u8 rest[0x1C]; } Ent;
extern Ent gMenuEntries[];
extern u8 gMenuLevelModeMask;
void set_menu_level_mode(s32);

s32 entity_is_available(s32 arg0) {
    s32 i;
    for (i = 0; i < 0x1E; i++) {
        if (gMenuEntries[i].id == arg0) {
            set_menu_level_mode(arg0);
            return (gMenuEntries[i].flags & gMenuLevelModeMask) != 0;
        }
    }
    return 0;
}

