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

/**
 * Return the menu item reached by walking `index - 1` next links from
 * the page's first item, or NULL when the page has no items or the
 * list ends before that many steps. Callers pass the currently
 * selected row (e.g. activate_menu_row passes the save menu's
 * selected-row byte) to fetch the item under the cursor.
 */
ShadowmanMenuItem *get_menu_item(ShadowmanMenuPage *page, s32 index) {
    s32 stepsRemaining;
    ShadowmanMenuItem *item;

    item = page->firstItem;
    if (item != NULL) {
        stepsRemaining = index - 1;
loop_2:
        if (stepsRemaining > 0) {
            item = item->next;
            stepsRemaining -= 1;
            if (item == NULL) {
                goto block_4;
            }
            goto loop_2;
        }
    } else {
block_4:
        item = NULL;
    }
    return item;
}
