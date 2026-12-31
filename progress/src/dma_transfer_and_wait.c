s32 post_dma_transfer(void *, s32, s32, s32, s32, s32, void *);
s32 receive_message(void *, void *, s32);
void osCreateMesgQueue(void *, void *, s32);

void dma_transfer_and_wait(s32 arg0, s32 arg1, s32 arg2) {
    s8 sp20[24];
    s8 sp38[24];
    s8 sp50[4];

    osCreateMesgQueue(sp38, sp50, 1);
    if (post_dma_transfer(sp20, 0, 0, arg0, arg1, arg2, sp38) != 0) {
        __builtin_mips_debug_break_1_2();
    }
    receive_message(sp38, 0, 1);
}
