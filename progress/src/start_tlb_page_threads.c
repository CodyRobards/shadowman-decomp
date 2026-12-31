extern void init_thread_control_block(void *, s32, void *, s32, void *, s32);
extern void set_os_event_message(s32, void *, void *);
extern void resume_thread(void *);
extern u8 tlb_page_manager_thread_entry;
extern u8 dma_request_thread_entry;
extern u8 gTlbPageManager;

/**
 * Starts the two TLB page-manager helper threads. The page manager's
 * message field at +0x28 is cleared and registered as OS event 0xC, then
 * the page-manager message-loop thread (priority 0x63) and the DMA request
 * thread (priority 0x62) are created inside the page-manager block and
 * resumed; each thread's control block doubles as the previous thread's
 * stack top.
 */
void start_tlb_page_threads(void) {
    u8 *pageManager;
    void *dmaThreadControlBlock;
    void *managerThreadControlBlock;

    pageManager = &gTlbPageManager;
    *(s16 *)(pageManager + 0x28) = 0;
    set_os_event_message(0xC, pageManager + 0x2C, pageManager + 0x28);
    managerThreadControlBlock = pageManager + 0xC8;
    dmaThreadControlBlock = pageManager + 0x4F8;
    init_thread_control_block(managerThreadControlBlock, 0x63, &tlb_page_manager_thread_entry, 0, dmaThreadControlBlock, 0x7B);
    resume_thread(managerThreadControlBlock);
    init_thread_control_block(dmaThreadControlBlock, 0x62, &dma_request_thread_entry, 0, pageManager + 0x928, 0x7C);
    resume_thread(dmaThreadControlBlock);
}
