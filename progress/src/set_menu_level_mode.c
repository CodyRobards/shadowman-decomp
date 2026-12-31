/* One row (0x34 bytes) of the level table gLevels: the s16 at +8 is the
 * level-mode value set_menu_level_mode / init_menu_screen read. */
typedef struct LevelTableRow {
    u8 pad00[8];
    s16 value;
    u8 pad0A[0x2A];
} LevelTableRow;

extern LevelTableRow gLevels[];
extern s32 gLevelId;
extern u8 gMenuLevelModeMask;

/**
 * Set the menu availability mask for the current level: bit 1 when the
 * current level row's value (+8) is 0, bit 2 when it is nonzero, plus
 * bit 4 when gLevelId is outside 4..15. Menu code tests a menu entry by
 * AND-ing its flags with this mask (see entity_is_available), and
 * init_menu_screen refreshes it when the menu opens.
 */
void set_menu_level_mode(void) {
    if (gLevels[gLevelId].value == 0) {
        gMenuLevelModeMask = 1;
    } else {
        gMenuLevelModeMask = 2;
    }
    if ((u32)(gLevelId - 4) >= 0xC) {
        gMenuLevelModeMask |= 4;
    }
}
