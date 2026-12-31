typedef struct { s16 id; u8 pad[0x1E]; } Entry;
typedef s32 M2C_UNK;
extern s32 gInputPressed;
extern Entry gMenuEntries[];
extern u8 gMenuCursorCol, gMenuCursorRow, gMenuCursorIndex;
extern s8 menuActorEntry[];
void unequip_menu_entry(s32);
void activate_selected_menu_entry(s32);
void clear_slot_actors(s32);
/**
 * Menu grid navigation input: pressed bits move the cursor over the 5x6
 * item grid with wraparound (gMenuCursorIndex = row*5 + col), confirm
 * (0x400) activates/equips the selected entry - clearing both equip
 * slots first when the other slot holds a different entry - and the
 * 0x100/0x200 bits activate for slot 0/1 respectively.
 */
void handle_menu_grid_input(void) {
    s32 equipSlot;
    s16 selectedId;
    s32 *var_v0;
    s32 pressedButtons;
    if (gInputPressed & 4) {
        if (gMenuCursorCol) {
            gMenuCursorCol--;
            gMenuCursorIndex--;
        } else {
            gMenuCursorCol = 4;
            gMenuCursorIndex += 4;
        }
    } else if (gInputPressed & 8) {
        if (gMenuCursorCol < 4) {
            gMenuCursorCol++;
            gMenuCursorIndex++;
        } else {
            gMenuCursorCol = 0;
            gMenuCursorIndex -= 4;
        }
    }
    if (gInputPressed & 1) {
        if (gMenuCursorRow) {
            gMenuCursorRow--;
            gMenuCursorIndex -= 5;
        } else {
            gMenuCursorRow = 5;
            gMenuCursorIndex += 0x19;
        }
    } else if (gInputPressed & 2) {
        if (gMenuCursorRow < 5) {
            gMenuCursorRow++;
            gMenuCursorIndex += 5;
        } else {
            gMenuCursorRow = 0;
            gMenuCursorIndex -= 0x19;
        }
    }
    if (gInputPressed & 0x400) {
        selectedId = gMenuEntries[gMenuCursorIndex].id;
        if (selectedId == 0 || selectedId == 0x16 || selectedId == 0x18 || selectedId == 0x1D || selectedId == 4) {
            activate_selected_menu_entry(0);
            var_v0 = (s32 *)0x80030000;
        } else if (menuActorEntry[0] != -1 || (menuActorEntry[1] != menuActorEntry[0])) {
            clear_slot_actors(0);
            unequip_menu_entry(0);
            unequip_menu_entry(1);
            goto block_27;
        } else {
            var_v0 = (s32 *)&gInputPressed;
        }
    } else {
block_27:
        var_v0 = (s32 *)&gInputPressed;
    }
    pressedButtons = gInputPressed;
    equipSlot = 0;
    if ((pressedButtons & 0x100) || (equipSlot = 1, (pressedButtons & 0x200) != 0)) {
        activate_selected_menu_entry(equipSlot);
    }
}
