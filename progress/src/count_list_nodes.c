/* identical to func_800276A4 in RUGRATS IN PARIS (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
/**
 * Counts the nodes in a singly linked list whose next pointer is its first word, returning 0 for an
 * empty (NULL) list. Called with the heap block list head to count heap blocks.
 */
s32 count_list_nodes(s32 *head) {
    s32 *node;
    s32 count;

    node = head;
    count = 0;
    if (node != NULL) {
        do {
            node = (s32 *) *node;
            count += 1;
        } while (node != NULL);
    }
    return count;
}
