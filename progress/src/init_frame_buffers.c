s32 mem_block_alloc_zeroed(s32, s32, s32);
extern s32 gFrameBufferPtrs;

/**
 * Allocates one 0x44000-byte zeroed block and stores pointers to its two 0x22000-byte halves in
 * gFrameBufferPtrs[0] and gFrameBufferPtrs[1]: the double framebuffers selected by gFrameBufferIndex.
 * Called during boot/init.
 */
void init_frame_buffers(void) {
    s16 nextIndex;
    s16 bufferIndex;
    s32 bufferPtr;

    bufferPtr = mem_block_alloc_zeroed(0x44000, 3, 0);
    bufferIndex = 0;
    do {
        *(s32 *)(((s32) (bufferIndex << 0x10) >> 0xE) + (u8 *)&gFrameBufferPtrs) = bufferPtr;
        nextIndex = bufferIndex + 1;
        bufferIndex = nextIndex;
        bufferPtr += 0x22000;
    } while (nextIndex < 2);
}

