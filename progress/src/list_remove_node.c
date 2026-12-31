s32 set_interrupt_mask(s32);
extern void *gMaskedMessageListenerHead;

void list_remove_node(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    void *temp_v1;

    temp_a0 = set_interrupt_mask(1);
    temp_v1 = *(void **)((char *)arg0 + 8);
    temp_v0 = *(s32 *)((char *)arg0 + 0xC);
    if (temp_v1 != 0) {
        *(s32 *)((char *)temp_v1 + 0xC) = temp_v0;
    }
    if (temp_v0 != 0) {
        *(void **)((char *)temp_v0 + 8) = temp_v1;
    } else {
        gMaskedMessageListenerHead = temp_v1;
    }
    set_interrupt_mask(temp_a0);
}

