typedef struct { char pad[0x18]; u8 *buf; s32 pad2; s16 n; } T;
extern T *gCurrentLevel;
extern s32 gLevelStream;
s8 stream_read_u8();

/**
 * Point gCurrentLevel->buf at dst, then read (bitCount+7)/8 bytes from
 * the level stream into it, where bitCount is gCurrentLevel->n (a
 * bit-packed field's length in bits). Returns dst advanced by that byte
 * count (as an integer), matching how the level loader chains its
 * buffers. Called from the level loader (func_802CF620).
 */
s32 stream_read_packed_bytes(u8 *dst) {
    s32 bitCount;
    u32 index;
    s32 byteCount;
    bitCount = gCurrentLevel->n;
    gCurrentLevel->buf = dst;
    byteCount = (bitCount + 7) / 8;
    for (index = 0; index < byteCount; index++) {
        gCurrentLevel->buf[index] = stream_read_u8(gLevelStream);
    }
    dst += byteCount;
    return (s32)dst;
}
