s32 send_message(s32, s32, s32);
s32 set_mem(void *, s32, s32);
extern s32 gPageNodeListHead[];

/**
 * TLB page-manager message type 3 handler: converts the requested byte size (+4) to a page count,
 * walks gPageNodeListHead to the tail to take the next even base page (at least 0x800, after the last
 * group's basePage+pageCount), links the supplied group node (+8) in there, clears its slot list to
 * 0xFF, and replies on the message's queue (+0xC) with basePage<<12.
 */
void allocate_tlb_page_group(void *message) {
    s8 *group;
    s32 *node;
    s32 *tail;
    s32 slotClearCount;
    s32 pageCount;
    s32 roundedSize;
    u32 basePage;
    s32 requestedBytes;

    basePage = 0;
    requestedBytes = *(s32 *)((s8 *)message + 4);
    roundedSize = requestedBytes + 0xFFF;
    if (roundedSize < 0) {
        roundedSize = requestedBytes + 0x1FFE;
    }
    pageCount = roundedSize >> 12;
    slotClearCount = (pageCount + 1) & ~1;
    group = *(s8 **)((s8 *)message + 8);
    if (*(s32 *)(group + 8) & 1) {
        *(s8 **)(group + 0x10) = group + 0x18 + (pageCount << 2);
    } else {
        *(s8 **)(group + 0x10) = group + 0x18;
    }
    node = (s32 *)gPageNodeListHead;
    tail = NULL;
    if (node != NULL) {
        do {
            tail = node;
            node = *(s32 **)tail;
            basePage = *(u16 *)((s8 *)tail + 4) + *(u16 *)((s8 *)tail + 6);
        } while (node != NULL);
    }
    if (basePage & 1) {
        basePage += 1;
    }
    if (basePage < 0x800U) {
        basePage = 0x800;
    }
    *(u16 *)(group + 4) = basePage;
    *(s16 *)(group + 6) = (s16)pageCount;
    *(s32 *)group = 0;
    *tail = (s32)group;
    set_mem(*(void **)(group + 0x10), 0xFF, slotClearCount);
    send_message(*(s32 *)((s8 *)message + 0xC), basePage << 12, 1);
}

