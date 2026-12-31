typedef struct N { char pad[0x34]; struct N *next; } N;
typedef struct H { int pad; N *head; N *tail; } H;
/**
 * Returns the 1-based position of the tail node in a menu item list: counts nodes from head, stopping
 * before tail or at the end of the list. Menu callers subtract 1 to get a 0-based row.
 */
int get_selected_index(H *list) {
    int index = 1;
    N *node;
    for (node = list->head; node != 0 && node != list->tail; node = node->next) {
        index++;
    }
    return index;
}

