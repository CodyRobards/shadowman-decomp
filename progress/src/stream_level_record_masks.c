s8 stream_read_u8(s32);
extern u8 *gCurrentLevel;
extern s32 gLevelStream;

/* One 0x28-byte level record (same layout as in stream_level_records):
 * maskBytes at +0x20 is filled here. The record array is at
 * gCurrentLevel+8 and its count (s16) at gCurrentLevel+0x20. */
typedef struct {
  u16 unk0, unk2;
  u16 pad4[3];
  u8 byte0A, byte0B;
  u16 minX, maxX, minY, maxY, minZ, maxZ;
  u16 centreX, centreY, centreZ;
  u16 unk1E;
  u8 *maskBytes;
  u8 byte24;
  u8 pad25[3];
} LevelStreamRecordLocal;

/**
 * Fill the per-record mask byte arrays from the level stream (called by
 * the level loader with the mask buffer base). For each of the records
 * at gCurrentLevel+8: point its maskBytes (+0x20) at the running cursor
 * into the mask buffer, copy (count+7)/8 bytes from the stream into it
 * (one bit per record), and advance the cursor by that many bytes.
 * Returns the cursor past the last mask. The first loop walks the
 * record count with no body, as in the original.
 */
s32 stream_level_record_masks(s32 maskBuffer) {
    s32 recordIndex;
    s32 byteIndex;
    s32 maskCursor;

    maskCursor = maskBuffer;
    recordIndex = 0;
    if (recordIndex < *(s16 *)(gCurrentLevel + 0x20)) {
        do {
            recordIndex++;
        } while (recordIndex < *(s16 *)(gCurrentLevel + 0x20));
    }
    recordIndex = 0;
    for (; recordIndex < *(s16 *)(gCurrentLevel + 0x20); recordIndex++) {

            byteIndex = 0;
            ((LevelStreamRecordLocal *)(*(u8 **)(gCurrentLevel + 8) + recordIndex * 0x28))->maskBytes = (u8 *)maskCursor;
            while (byteIndex < (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8) {
                *(s8 *)(((LevelStreamRecordLocal *)(*(u8 **)(gCurrentLevel + 8) + recordIndex * 0x28))->maskBytes + byteIndex) = stream_read_u8(gLevelStream);
                byteIndex++;
            }
            maskCursor += (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8;
}
    return maskCursor;
}
