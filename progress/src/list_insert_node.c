s32 set_interrupt_mask();
extern char gSpTaskState[];
/**
 * Inserts a thread-list node at the head of the global list (at gSpTaskState+0x10) with interrupts
 * masked: node->priority = priority, node->queue = queue, node->next = old head, node->prev = NULL,
 * and the old head's prev is patched to the new node. Restores the previous interrupt mask before
 * returning.
 */
void list_insert_node(void *node, s32 queue, s32 priority) {
    unsigned int savedInterruptMask;
    char *listState;
    void *oldHead;
    void *previousHead;
    do { savedInterruptMask = set_interrupt_mask(1);
    listState = gSpTaskState;
    ((volatile s32 *)node)[0] = priority;
    ((volatile s32 *)node)[1] = queue;
    oldHead = *(void *volatile *)(listState + 0x10);
    ((void **)node)[2] = oldHead;
    ((s32 *)node)[3] = 0;
    previousHead = *(void **)(listState + 0x10);
    if (previousHead != 0) {
        ((void **)previousHead)[3] = node;
    } } while (0);
    *(void **)(listState + 0x10) = node;
    set_interrupt_mask(savedInterruptMask);
}
