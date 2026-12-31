/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

void *allocate_list_node();                              /* extern */

/**
 * Allocate a node from the list-node pool and link it in immediately after the sentinel head of a
 * doubly-linked list (listHead->next becomes the new node, whose prev points back at the head). The
 * caller-supplied words are stored at +0x08, +0x10 and +0x18, the short at +0x14, and +0x16 is
 * cleared. Returns the new node, or NULL if the pool is exhausted.
 */
void *insert_new_object_node(void **listHead, s32 field08Value, s32 field14Value, s32 field10Value, s32 field18Value) {
    register void *newNode;

    newNode = allocate_list_node();
    if (newNode != NULL) {
        (*(void **)((char *)(newNode) + 0)) = (void *) *listHead;
        (*(void ***)((char *)(newNode) + 4)) = listHead;
        (*(void **)((char *)(*listHead) + 4)) = newNode;
        *listHead = newNode;
        (*(s16 *)((char *)(newNode) + 0x14)) = field14Value;
        (*(s32 *)((char *)(newNode) + 8)) = field08Value;
        (*(s32 *)((char *)(newNode) + 0x10)) = field10Value;
        (*(s16 *)((char *)(newNode) + 0x16)) = 0;
        (*(s32 *)((char *)(newNode) + 0x18)) = field18Value;
    }
    return newNode;
}

