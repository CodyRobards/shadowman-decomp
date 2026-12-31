typedef struct { u8 pad0[0xB]; u8 tlbSlot; u8 padC[4]; } TlbPageNode;
typedef struct { s32 unk0; u32 sourceAddress; s32 size; s16 kind; s16 page; void *buffer; void *faultingThread; u8 *frameTableEntry; } OverlayLoadMessage;
typedef struct { u8 pad0[4]; u16 firstPage; u8 pad6[2]; s32 isCompressed; u32 romBase; u8 *frameTable; u32 compressedOffsets[1]; } OverlayEntry;
typedef struct {
    s32 unk0;
    s32 faultCount;
    s32 compressedLoadCount;
    s32 rawLoadCount;
    u32 lastFaultAddress;
    u8 pad14[0x928 - 0x14];
    TlbPageNode pageNodes[(0x1228 - 0x928) / 0x10];
    u8 loadQueue[0x1378 - 0x1228];
    u8 mappedNodeList[8];
} TlbPageManager;
typedef struct { u8 pad0[0x12]; u16 state; u8 pad14[3]; u8 id; u8 pad18[0x108]; u32 cause; u32 badVaddr; } FaultingThread;

extern TlbPageManager gTlbPageManager;
extern u8 D_8004C680[];
FaultingThread *get_current_thread(void);
OverlayEntry *find_overlay_entry_for_page(u32);
void unlink_list_node(void *, void *);
void map_pages_to_tlb_slot(s16, void *, u8, u8 *);
void link_list_node(void *, void *);
void resume_thread(void *);
void receive_message(void *, void *, s32);
void *acquire_free_tlb_slot();
void send_message(void *, void *, s32);
void handle_unexpected_exception(void *);

/**
 * TLB page-fault (refill) handler for the overlay/paging system.
 * On a TLB refill fault (cause 4 or 8) it looks up the overlay entry
 * covering the faulting page. If that page is already resident it maps
 * it into its TLB slot and resumes the faulting thread; otherwise it
 * acquires a free slot and queues a load message (raw or compressed)
 * for the loader thread. Anything else goes to the unexpected-exception
 * handler.
 */
void handle_tlb_page_fault(void) {
    FaultingThread *thread;
    OverlayEntry *entry;
    OverlayLoadMessage *loadMsg;
    TlbPageNode *pageNode;
    u32 faultPage;
    u8 *frameIndex;
    s32 isCompressed;
    s32 causeCode;

    thread = get_current_thread();
    causeCode = thread->cause & 0x7C;
    if (causeCode == 4 || causeCode == 8) {
        gTlbPageManager.faultCount++;
        faultPage = thread->badVaddr >> 12;
        entry = find_overlay_entry_for_page(faultPage);
        if (entry != 0) {
            gTlbPageManager.lastFaultAddress = thread->badVaddr;
            frameIndex = entry->frameTable + (faultPage - entry->firstPage);
            isCompressed = entry->isCompressed;
            if (*frameIndex != 0xFF) {
                pageNode = &gTlbPageManager.pageNodes[*frameIndex];
                if (pageNode->tlbSlot == 0xFF) {
                    unlink_list_node(gTlbPageManager.mappedNodeList, pageNode);
                    map_pages_to_tlb_slot(faultPage, pageNode, thread->id, frameIndex);
                    link_list_node(gTlbPageManager.mappedNodeList, pageNode);
                }
                thread->state = 2;
                resume_thread(thread);
            } else {
                receive_message(gTlbPageManager.loadQueue, &loadMsg, 1);
                if (isCompressed) {
                    gTlbPageManager.compressedLoadCount++;
                    {
                        u32 start = entry->compressedOffsets[faultPage - entry->firstPage];
                        s32 prev = entry->firstPage - 1;
                        u32 end = entry->compressedOffsets[faultPage - prev];
                        loadMsg->kind = 1;
                        loadMsg->sourceAddress = start & ~1;
                        loadMsg->size = (end & ~1) - start;
                    }
                } else {
                    gTlbPageManager.rawLoadCount++;
                    loadMsg->sourceAddress = entry->romBase + ((faultPage - entry->firstPage) << 12);
                    loadMsg->size = 0x1000;
                    loadMsg->kind = 0;
                }
                loadMsg->buffer = acquire_free_tlb_slot();
                loadMsg->page = faultPage;
                loadMsg->frameTableEntry = frameIndex;
                loadMsg->faultingThread = thread;
                send_message(D_8004C680, loadMsg, 1);
            }
            return;
        }
    }
    handle_unexpected_exception(thread);
}
