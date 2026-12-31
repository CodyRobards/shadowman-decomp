s32 mem_block_alloc_zeroed(s32 arg0, s32 arg1, s32 arg2);
extern u8 *gCurrentLevel;

/**
 * For every level entry (the 0x28-byte records at gCurrentLevel+8) whose mask pointer at +0x20 is
 * still null, allocate a (entryCount+7)/8-byte buffer — one set bit per entry — and fill it with 0xFF.
 * Runs during level loading, just before the level's own mask is allocated the same way.
 */
void allocate_level_entry_masks(void)
{
    s32 entryIndex;
    s32 byteIndex;
    s32 totalBytes;
    u8 *maskCursor;

    totalBytes = 0;
    for (entryIndex = 0; entryIndex < *(s16 *)(gCurrentLevel + 0x20); entryIndex++) {
        if (*(s32 *)(*(u8 **)(gCurrentLevel + 8) + entryIndex * 0x28 + 0x20) == 0) {
            totalBytes += (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8;
        }
    }
    if (totalBytes != 0) {
        maskCursor = (u8 *)mem_block_alloc_zeroed(totalBytes, 2, 0);
        for (entryIndex = 0; entryIndex < *(s16 *)(gCurrentLevel + 0x20); entryIndex++) {
            if (*(s32 *)(*(u8 **)(gCurrentLevel + 8) + entryIndex * 0x28 + 0x20) == 0) {
                *(u8 **)(*(u8 **)(gCurrentLevel + 8) + entryIndex * 0x28 + 0x20) = maskCursor;
                byteIndex = 0;
                while (byteIndex < (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8) {
                    *(*(u8 **)(*(u8 **)(gCurrentLevel + 8) + entryIndex * 0x28 + 0x20) + byteIndex) = 0xFF;
                    byteIndex++;
                }
                maskCursor += (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8;
            }
        }
    }
}

