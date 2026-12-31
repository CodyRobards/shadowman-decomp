extern void *alloc_buffer(s32);
extern SpriteBufferBlock *gSpriteListHead;
extern SpriteBufferBlock *gSpriteCurrentBlock;
extern void *gSpriteNextRecord;

/**
 * Hands out the next 0x1C-byte Sprite record for queue_sprite() and
 * friends to fill in this frame. Records come from SPRITE_BLOCK_SIZE
 * blocks of SPRITE_RECORDS_PER_BLOCK records linked from
 * gSpriteListHead; gSpriteNextRecord is the cursor into the newest
 * block (gSpriteCurrentBlock) and is NULL once that block is full, in
 * which case a new block is allocated, linked after the current one
 * and its first record returned. Returns NULL if allocation fails.
 */
void *alloc_sprite_record(void) {
    void *record;
    SpriteBufferBlock *newBlock;
    if (gSpriteNextRecord != NULL) {
        record = gSpriteNextRecord;
        gSpriteNextRecord = (char *)record + SPRITE_RECORD_SIZE;
        gSpriteCurrentBlock->usedCount++;
        if ((s16)gSpriteCurrentBlock->usedCount >= gSpriteCurrentBlock->capacity) {
            gSpriteNextRecord = NULL;
        }
    } else {
        newBlock = (SpriteBufferBlock *)alloc_buffer(SPRITE_BLOCK_SIZE);
        record = NULL;
        if (newBlock != NULL) {
            newBlock->usedCount = 1;
            newBlock->next = NULL;
            newBlock->capacity = SPRITE_RECORDS_PER_BLOCK;
            if (gSpriteListHead != NULL) {
                SpriteBufferBlock *previousBlock = gSpriteCurrentBlock;
                gSpriteCurrentBlock = newBlock;
                previousBlock->next = newBlock;
            } else {
                gSpriteCurrentBlock = newBlock;
                gSpriteListHead = newBlock;
            }
            record = (char *)newBlock + 8;
            gSpriteNextRecord = (char *)newBlock + 0x24;
        }
    }
    return record;
}
