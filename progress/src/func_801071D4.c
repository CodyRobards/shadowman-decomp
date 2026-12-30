s32 receiveMessage(void *, s16 **, s32);
void handle_tlb_page_fault(void);
void func_80106E34(s16 *);
void allocate_tlb_page_group(s16 *);
void release_tlb_page_group(s16 *);
extern char gTlbPageManagerQueue[];

void func_801071D4(void) {
    s16 *message;

    for (;;) {
        receiveMessage(gTlbPageManagerQueue, &message, 1);
        switch (*message) {
        case 0:
            handle_tlb_page_fault();
            break;
        case 1:
            func_80106E34(message);
            break;
        case 3:
            allocate_tlb_page_group(message);
            break;
        case 2:
            release_tlb_page_group(message);
            break;
        default:
            break;
        }
    }
}

