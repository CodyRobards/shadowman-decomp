s32 set_interrupt_mask();
extern char gSpTaskState[];
void list_insert_node(void *arg0, s32 arg1, s32 arg2) {
    unsigned int temp_v0;
    char *g;
    void *head_1;
    void *head_2;
    do { temp_v0 = set_interrupt_mask(1);
    g = gSpTaskState;
    ((volatile s32 *)arg0)[0] = arg2;
    ((volatile s32 *)arg0)[1] = arg1;
    head_1 = *(void *volatile *)(g + 0x10);
    ((void **)arg0)[2] = head_1;
    ((s32 *)arg0)[3] = 0;
    head_2 = *(void **)(g + 0x10);
    if (head_2 != 0) {
        ((void **)head_2)[3] = arg0;
    } } while (0);
    *(void **)(g + 0x10) = arg0;
    set_interrupt_mask(temp_v0);
}
