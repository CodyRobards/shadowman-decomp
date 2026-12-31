extern char gEffectState[];
extern char gActionButtonTextTable[];

/**
 * Finds a button code in gActionButtonTextTable's 13 entries (u16 code at +0, stride 0x1C) and returns
 * that entry's string pointer for the current language (gEffectState+0x8E), used to label bound
 * actions in the controls menu. The u32 pointer arithmetic in the return is kept as in the original so
 * the addressing matches.
 */
s32 get_action_button_text(s32 buttonCode) {
    u32 entryIndex = 0;
    char *entry;
    char *buttonTextTable;
    s32 entryOffset;
    char *state;
    buttonCode &= 0xFFFF;
    buttonTextTable = gActionButtonTextTable;
    state = gEffectState;
    entry = buttonTextTable;
    entryOffset = entryIndex;
    for (; entryIndex < 0xD; entryIndex++) {
        if (*(u16 *)entry == buttonCode) {
            entry += 0x1C;
            return *(s32 *)((u32)(state[0x8E] * 4 + entryOffset) + (u32)buttonTextTable + 4);
        }
        entry += 0x1C;
        entryOffset += 0x1C;
    }
}

