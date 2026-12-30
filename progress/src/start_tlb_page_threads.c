extern void init_thread_control_block(void *, s32, void *, s32, void *, s32);
extern void set_os_event_message(s32, void *, void *);
extern void resume_thread(void *);
extern u8 D_1071D4;
extern u8 D_10728C;
extern u8 gTlbPageManager;

void start_tlb_page_threads(void) {
    u8 *base;
    void *s1;
    void *s2;

    base = &gTlbPageManager;
    *(s16 *)(base + 0x28) = 0;
    set_os_event_message(0xC, base + 0x2C, base + 0x28);
    s2 = base + 0xC8;
    s1 = base + 0x4F8;
    init_thread_control_block(s2, 0x63, &D_1071D4, 0, s1, 0x7B);
    resume_thread(s2);
    init_thread_control_block(s1, 0x62, &D_10728C, 0, base + 0x928, 0x7C);
    resume_thread(s1);
}

