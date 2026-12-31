extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern SpriteBufferBlock *gSpriteListHead;
extern SpriteBufferBlock *gSpriteCurrentBlock;
extern s32 gSpriteNextRecord;
extern s32 gSpriteDlWords;
extern s32 gSpriteQueueWordD0;
extern f32 gBytesPerTexel[4];
extern s16 gScreenHeightTimes4;
extern s16 gScreenWidthTimes4;

/**
 * Resets the sprite queue for a new frame: drops the queued sprite blocks
 * (list head, current block and next-record cursor), zeroes the word after
 * gSpriteDlWords (gSpriteQueueWordD0, no reader found) and restores
 * gSpriteDlWords to its 4-word starting value. It also refreshes the
 * screen width/height scaled by 4 (spawn_sprite compares its x4-scaled
 * sprite position against them) and reloads the bytes-per-texel table
 * indexed by texel size (gBytesPerTexel[siz], used by queue_sprite and
 * the strip drawers) from the ROM floats at 0x200118/0x200124/0x20011C/
 * 0x200120.
 */
void reset_sprite_queue_state(void) {
    gSpriteNextRecord = 0;
    gSpriteCurrentBlock = NULL;
    gSpriteListHead = NULL;
    gSpriteQueueWordD0 = 0;
    gSpriteDlWords = 4;
    gScreenHeightTimes4 = gScreenHeight * 4;
    gScreenWidthTimes4 = gScreenWidth * 4;
    gBytesPerTexel[0] = *(f32 *)(uintptr_t)0x200118;
    gBytesPerTexel[1] = *(f32 *)(uintptr_t)0x200124;
    gBytesPerTexel[2] = *(f32 *)(uintptr_t)0x20011C;
    gBytesPerTexel[3] = *(f32 *)(uintptr_t)0x200120;
}
