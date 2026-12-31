typedef struct { s8 a, b, c; } T3;
extern T3 D_2D70E0;
extern u8 menuLanguage;
extern void mark_object_finished(void *);
extern s32 get_selected_index(s32);

/**
 * Menu callback: gets the selected entry's position in the selection list stored at menuObject+0x28,
 * makes it 0-based, and stores the language code at that index of the three-byte gMenuLanguageCodes
 * table in menuLanguage, then marks the menu object finished.
 */
void set_menu_language_from_selection(void *menuObject) {
    T3 languageCodes = D_2D70E0;
    u8 languageIndex = get_selected_index(*(s32 *)((u8 *)menuObject + 0x28)) - 1;
    menuLanguage = ((s8 *)&languageCodes)[languageIndex];
    mark_object_finished(menuObject);
}

