typedef struct { u8 pad0[0xA]; u8 id; u8 padB[5]; } TlbPageNode;
typedef struct { u16 pageIndex; u8 flagB; u8 flagC; } TlbPageSlot;
typedef struct { u8 pad[0x1C]; } TlbPageEntry;
typedef struct {
    u8 pad0[0x2C];
    u8 requestQueue[0x18];
    u32 requestMsgs[0x21];
    u8 padC8[0x928 - 0xC8];
    TlbPageNode nodes[0x90];
    u8 freeEntryQueue[0x18];
    u32 freeEntryMsgs[8];
    u8 queue2[0x18];
    u32 msgs2[8];
    TlbPageEntry entries[8];
    s32 list[2];
    u8 buf[0x200];
    TlbPageSlot slots[0x1F];
    s32 unk15FC;
    u16 bufSize;
    u16 pageCount;
    s32 unk1604;
    void *regionStart;
    void *pageBuf;
    s32 unk1610;
    u16 copiedRegionMapped;
    u16 unk1616;
} TlbPageManager;

void byte_memset(void *, s32, s32);
void dma_transfer_and_wait(void *, void *, s32);
void start_tlb_page_threads(void);
void link_list_node(void *, void *);
void set_tlb_entry(s32, s32, s32, s32, s32, s32);
void send_message(void *, void *, s32);
void invalidate_dcache(u32, u32);
void invalidate_icache(u32, u32);
void osCreateMesgQueue(void *, void *, s32);
void osWritebackDCacheAll(void);
extern u32 gRamSize;
extern TlbPageManager gTlbPageManager;
extern u8 gCopiedRegionStart[];
extern u8 gCopiedRegionEnd[];

/**
 * Initialise the TLB page manager at boot: clear the manager and its page
 * buffer, mark every slot free, link the 0x90 page nodes into a list with
 * sequential ids, and create its three message queues. It records the
 * 4K page count of the region starting at gCopiedRegionStart (the buffer
 * at buf); when RAM exceeds 0x5FFFFF that region is copied to 0x80600000
 * and TLB-mapped. Finally the caches are flushed, one free entry is sent
 * per entry slot, and the page manager threads are started.
 */
void init_tlb_page_manager(void) {
    u32 i;

    byte_memset(&gTlbPageManager, 0, sizeof(TlbPageManager));
    byte_memset(gTlbPageManager.buf, 0xFF, 0x200);
    byte_memset(gTlbPageManager.nodes, 0xFF, 0x900);
    for (i = 0; i < 0x1F; i++) {
        gTlbPageManager.slots[i].pageIndex = 0xFFFF;
        gTlbPageManager.slots[i].flagB = 0xFF;
        gTlbPageManager.slots[i].flagC = 0xFF;
    }
    gTlbPageManager.list[1] = 0;
    gTlbPageManager.list[0] = 0;
    for (i = 0; i < 0x90; i++) {
        link_list_node(gTlbPageManager.list, &gTlbPageManager.nodes[i]);
        gTlbPageManager.nodes[i].id = i;
    }
    osCreateMesgQueue(gTlbPageManager.requestQueue, gTlbPageManager.requestMsgs, 0x21);
    osCreateMesgQueue(gTlbPageManager.freeEntryQueue, gTlbPageManager.freeEntryMsgs, 8);
    osCreateMesgQueue(gTlbPageManager.queue2, gTlbPageManager.msgs2, 8);
    gTlbPageManager.bufSize = 0x200;
    gTlbPageManager.regionStart = gCopiedRegionStart;
    gTlbPageManager.pageCount = ((uintptr_t)gCopiedRegionEnd - (uintptr_t)gCopiedRegionStart - 1) >> 12;
    gTlbPageManager.pageBuf = gTlbPageManager.buf;
    gTlbPageManager.unk1604 = 0;
    gTlbPageManager.unk15FC = 0;
    if (gRamSize > 0x5FFFFF) {
        dma_transfer_and_wait(gCopiedRegionStart, (void *)(uintptr_t)0x80600000, gTlbPageManager.pageCount << 12);
        set_tlb_entry(0, 0x1FE000, 0x200000, 0x600000, -1, 7);
        gTlbPageManager.copiedRegionMapped = 1;
    }
    osWritebackDCacheAll();
    invalidate_dcache(0x80000000, 0x800000);
    invalidate_icache(0x80000000, 0x800000);
    for (i = 0; i < 8; i++) {
        send_message(gTlbPageManager.freeEntryQueue, &gTlbPageManager.entries[i], 1);
    }
    start_tlb_page_threads();
}
