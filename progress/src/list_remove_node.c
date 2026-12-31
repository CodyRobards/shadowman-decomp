s32 set_interrupt_mask(s32);
extern void *gMaskedMessageListenerHead;

/**
 * Unlinks node from its doubly linked list with interrupts masked: node's prev (+0x08) and next
 * (+0x0C, held in an s32) are spliced together, or gMaskedMessageListenerHead is advanced to prev when
 * there is no next, then the saved interrupt mask is restored.
 */
void list_remove_node(void *node) {
    s32 savedInterruptMask;
    s32 next;
    void *prev;

    savedInterruptMask = set_interrupt_mask(1);
    prev = *(void **)((char *)node + 8);
    next = *(s32 *)((char *)node + 0xC);
    if (prev != 0) {
        *(s32 *)((char *)prev + 0xC) = next;
    }
    if (next != 0) {
        *(void **)((char *)next + 8) = prev;
    } else {
        gMaskedMessageListenerHead = prev;
    }
    set_interrupt_mask(savedInterruptMask);
}

