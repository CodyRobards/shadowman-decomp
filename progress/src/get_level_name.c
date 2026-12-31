/* One level-select menu entry (0x1C bytes; 17 at menuEntries, per
 * init_level_select_menu): the flag that unlocks the level, whether it is
 * currently available, its level key, and the level's name in each of the
 * six menu languages (names[menuLanguage]). Kept local: sibling menu
 * functions define their own MenuEntry copies, so a shared one conflicts. */
typedef struct {
    s16 flagId;
    u8 available;
    u8 levelKey;
    char *names[6];
} LevelMenuEntry;

extern u8 levelMenuEntryIndex[];
extern char fallbackLevelName[];
extern LevelMenuEntry menuEntries[];
extern u8 menuLanguage;

/**
 * Returns the current language's name for a level: level ids below 0x14 are
 * mapped through levelMenuEntryIndex to a menuEntries entry, whose names[]
 * is indexed by menuLanguage; higher ids have no entry and get
 * fallbackLevelName. draw_status_screen passes gLevelId and draws the
 * result centred at the top of the status screen.
 */
char *get_level_name(u32 levelId) {
    char *name;

    if (levelId < 0x14) {
        levelId = levelMenuEntryIndex[levelId];
        name = menuEntries[levelId].names[menuLanguage];
    } else {
        name = fallbackLevelName;
    }
    return name;
}
