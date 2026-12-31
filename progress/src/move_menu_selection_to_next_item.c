/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u8 gButtonCodeToggleFlags;

/**
 * Moves the menu selection to the next item: follows the item's +0x38 link from the current item,
 * wrapping from the end of the list to the head item (menu+4) and back down its +0x34 link chain to
 * the tail. Items with flag 0x100 are skipped (the search continues) unless the first button-code
 * toggle flag is set; if the current item itself has flag 0x20 the selection does not move. Called by
 * update_and_draw_menu when the down/next pad button is pressed.
 */
void *move_menu_selection_to_next_item(void *menu, void *currentItem) {
    void *item;

    item = currentItem;
    for (;;) {
        if (M2C_FIELD(item, u16 *, 0x1E) & 0x20) {
            return item;
        }
        if (!(M2C_FIELD(item, u16 *, 0x1E) & 0x20)) {
            item = M2C_FIELD(item, void **, 0x38);
            if (item == NULL) {
                item = M2C_FIELD(menu, void **, 4);
                if (M2C_FIELD(item, s32 *, 0x34) != 0) {
                    do {
                        item = M2C_FIELD(item, void **, 0x34);
                    } while (M2C_FIELD(item, s32 *, 0x34) != 0);
                }
            }
            if (!(M2C_FIELD(item, u16 *, 0x1E) & 0x100) || (gButtonCodeToggleFlags != 0)) {
                return item;
            }
            continue;
        }
        break;
    }
    return item;
}

