s32 receive_message(void *, s16 **, s32);
void handle_tlb_page_fault(void);
void handle_tlb_page_load_complete(s16 *);
void allocate_tlb_page_group(s16 *);
void release_tlb_page_group(s16 *);
extern char gTlbPageManagerQueue[];

/**
 * TLB page-manager thread loop: forever receive a message from gTlbPageManagerQueue and dispatch on
 * its first word — 0 handles a page fault, 1 handles a page load complete, 2 releases a page group and
 * 3 allocates one; unknown codes are ignored. The case order (0, 1, 3, 2) is kept as in the matched
 * source.
 */
void run_tlb_page_manager_message_loop(void) {
    s16 *pageMessage;

    for (;;) {
        receive_message(gTlbPageManagerQueue, &pageMessage, 1);
        switch (*pageMessage) {
        case 0:
            handle_tlb_page_fault();
            break;
        case 1:
            handle_tlb_page_load_complete(pageMessage);
            break;
        case 3:
            allocate_tlb_page_group(pageMessage);
            break;
        case 2:
            release_tlb_page_group(pageMessage);
            break;
        default:
            break;
        }
    }
}

