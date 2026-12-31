extern s32 gHeapBlockTable;
extern s32 gHeapBlockCount;

/**
 * Counts the run of free heap blocks (id 0xFFFF, as set by free_heap_blocks_for_key) at the end of
 * gHeapBlockTable, walking backwards from the last block until a used block or the start is reached.
 * Returns the count shifted left 8.
 */
s32 count_trailing_free_heap_blocks(void) {
    s32 index;
    s32 freeCount;
    char *block;

    index = gHeapBlockCount;
    index -= 1;
    freeCount = 0;
    if (index != 0) {
        block = (index * 8) + gHeapBlockTable;
        for (;;) {
            index -= 1;
            if (*(u16 *)block == 0xFFFF) {
                freeCount += 1;
                block -= 8;
                if (index != 0) {
                    continue;
                }
            }
            break;
        }
    }
    return freeCount << 8;
}

