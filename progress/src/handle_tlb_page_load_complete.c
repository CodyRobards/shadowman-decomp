void link_list_node(void *, void *); void prepend_list_node(void *, void *); void map_pages_to_tlb_slot(s16, void *, u8, u8 *); s32 send_message(s32 *, void *, s32); void resume_thread(void *); void invalidate_dcache(s32, s32); void invalidate_icache(s32, s32); extern s32 gTlbFreeEntryQueue[]; extern s32 gTlbMappedNodeList[];
typedef struct {
    u8 pad00[0x0E];
    s16 page;
    void *pageNode;
    ThreadControlBlock *faultingThread;
    u8 *frameTableEntry;
} TlbLoadCompleteMessage;

/**
 * Case 1 of the TLB page-manager loop (run_tlb_page_manager_message_loop): a page load has
 * finished, so map the loaded page and wake the thread that faulted on it.
 * If the frame-table entry is still 0xFF (the page pair was absent), the
 * page node is appended to the mapped-node list and both caches are
 * flushed for the page; otherwise the node is prepended to the list.
 * Either way the faulting thread is marked runnable, resumed, and this
 * pooled message is returned to the free-entry queue.
 */
void handle_tlb_page_load_complete(TlbLoadCompleteMessage *message) {
    if (*message->frameTableEntry == 0xFF) {
        link_list_node(gTlbMappedNodeList, message->pageNode);
        map_pages_to_tlb_slot(message->page, message->pageNode, *(u8 *)((char *)message->faultingThread + 0x17), message->frameTableEntry);
        invalidate_dcache((u16)message->page << 12, 0x1000);
        invalidate_icache((u16)message->page << 12, 0x1000);
        goto L_shared;
    }
    prepend_list_node(gTlbMappedNodeList, message->pageNode);
L_shared:
    message->faultingThread->state = 2;
    resume_thread(message->faultingThread);
    send_message(gTlbFreeEntryQueue, message, 1);
}
