/**
 * Moves a texture entry's internal pointers by the offset between its old and new locations. Every
 * header pointer and each non-null entry in its two per-texture tables is shifted by that delta so the
 * entry works at its new heap address.
 */
void rebase_texture_pointers(s32 originalBase, void *textureEntry) {
    s32 *firstSlot;
    s32 *secondSlot;
    s32 *sentinelSlot;
    s32 byteOffsetCopy;
    s32 relocationDelta;
    s32 firstValue;
    s32 secondValue;
    s32 sentinelValue;
    u32 index;
    u32 byteOffset;

    index = 0;
    relocationDelta = textureEntry - originalBase;
    (*(s32 *)((char *)(textureEntry) + 8)) = (s32) ((*(s32 *)((char *)(textureEntry) + 8)) + relocationDelta);
    (*(s32 *)((char *)(textureEntry) + 0xC)) = (s32) ((*(s32 *)((char *)(textureEntry) + 0xC)) + relocationDelta);
    (*(s32 *)((char *)(textureEntry) + 0x10)) = (s32) ((*(s32 *)((char *)(textureEntry) + 0x10)) + relocationDelta);
    (*(s32 *)((char *)(textureEntry) + 0x14)) = (s32) ((*(s32 *)((char *)(textureEntry) + 0x14)) + relocationDelta);
    if ((*(u16 *)((char *)(textureEntry) + 4)) != 0) {
        do {
            byteOffset = index * 4;
            byteOffsetCopy = byteOffset;
            firstSlot = byteOffsetCopy + (*(s32 *)((char *)(textureEntry) + 0x10));
            firstValue = *firstSlot;
            if (firstValue) {
                *firstSlot = firstValue + relocationDelta;
            }
            secondSlot = byteOffsetCopy + (*(s32 *)((char *)(textureEntry) + 0x14));
            secondValue = *secondSlot;
            if (secondValue) {
                *secondSlot = secondValue + relocationDelta;
            }
            index += 1;
        } while (index < (u16) (*(u16 *)((char *)(textureEntry) + 4)));
    }
    sentinelSlot = ((*(u16 *)((char *)(textureEntry) + 4)) * 4) + (*(s32 *)((char *)(textureEntry) + 0x14));
    sentinelValue = *sentinelSlot;
    if (sentinelValue != 0) {
        *sentinelSlot = sentinelValue + relocationDelta;
    }
}
