/* identical to ai_fifo_full in TWINE (local match library) (matched), with its names changed by decompdecomp */
/**
 * Return whether the N64 Audio Interface FIFO is full: read the AI status register at 0xA450000C and
 * test bit 31. start_ai_dma_transfer polls this before queueing the next audio DMA buffer.
 */
s32 ai_fifo_full(void) {
    s32 aiStatus = *(volatile s32 *)0xA450000C;
    return (aiStatus >> 31) != 0;
}

