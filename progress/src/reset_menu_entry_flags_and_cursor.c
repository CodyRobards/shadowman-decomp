typedef struct { char pad0[3]; unsigned char b3; char rest[0x20 - 4]; } Ent;
extern Ent gMenuEntries[30];
extern signed char menuEntry0Alt;
extern signed char gMenuCursorCol;
extern signed char gMenuCursorRow;
extern signed char gMenuCursorIndex;
extern signed char gRemainingInstanceCounts[];

void reset_menu_entry_flags_and_cursor(void) {
    int i;
    for (i = 0; i < 30; i++) {
        gMenuEntries[i].b3 &= 0xC7;
    }
    for (i = 0; i < 3; i++) {
        gRemainingInstanceCounts[i] = 0;
    }
    gMenuCursorCol = 0;
    gMenuCursorRow = 0;
    gMenuCursorIndex = 0;
    menuEntry0Alt = 0;
}
