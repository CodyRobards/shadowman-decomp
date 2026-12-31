extern void *gHeapBlockHead;

/**
 * Finds scratch space of at least requestedSize bytes inside a heap block: walks the block list headed
 * by gHeapBlockHead, rounds the request up to 4 bytes, and returns the block's address aligned up to 4
 * bytes when the block's size field (after its alignment padding) covers the request. Returns 0 when
 * no block has room. Used by coalesce_heap_blocks, which stores sorted block pointers in the returned
 * area.
 */
s32 find_scratch_space(s32 requestedSize) {
    void *block = gHeapBlockHead;
    s32 roundedSize = (requestedSize + 3) & ~3;
    s32 blockAddress;
    s32 alignmentPad;
    s32 blockSize;

    while (block != NULL) {
        blockAddress = *(s32 *)((u8 *)block + 8);
        alignmentPad = 4 - (blockAddress & 3);
        blockSize = *(s32 *)((u8 *)block + 0xC) & 0xFFFFFF;
        if (blockSize >= alignmentPad && (u32)(blockSize - alignmentPad) >= (u32)roundedSize) {
            return (blockAddress + 3) & ~3;
        }
        block = *(void **)block;
    }
    return 0;
}

