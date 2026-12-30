u8 stream_read_u8(s32);
s16 stream_read_s16(s32);
extern s32 gLevelStream;

/* One 0x12-byte triangle record in a model archive (array at model +0x14,
 * count from model header +0x30): +0x00 firstByte (streamed u8, also
 * accumulated into the running sum), +0x01 packedFlags (built below from
 * flag byte bits 1..6; the zero-allocated buffer starts it at 0), +0x02
 * secondByte (streamed u8), +0x06 prefixSum (running sum of firstByte over
 * previous records), +0x08 streamWord (streamed s16). Remaining bytes stay
 * zero from the zero-allocated model buffer. */
typedef struct {
    u8 firstByte;
    u8 packedFlags;
    u8 secondByte;
    u8 pad03;
    u8 pad04[2];
    s16 prefixSum;
    s16 streamWord;
    u8 pad0A[8];
} ModelTriangleRecord;

/**
 * Decode `recordCount` streamed triangle records into a zero-initialised
 * model buffer. Each record reads a first byte, a second byte and a flags
 * byte from the level stream: the high byte of the first word is kept, and
 * each set flag bit (bits 1..6) sets the corresponding packed flag bit
 * (bits 0..5) in the record's second byte. The record also stores the
 * running sum of first bytes from all previous records at +0x06, and one
 * streamed s16 at +0x08.
 */
void load_triangle_records(ModelTriangleRecord *records, s32 recordCount)
{
  u8 flags;
  s16 prefixSum;
  u16 maskedHeaderWord;
  prefixSum = 0;
  do
  {
    records->firstByte = stream_read_u8(gLevelStream);
    records->secondByte = stream_read_u8(gLevelStream);
    flags = stream_read_u8(gLevelStream);
    maskedHeaderWord = (*((u16 *) records)) & 0xFF80;
    *((u16 *) records) = maskedHeaderWord;
    if ((flags & 2))
    {
      *((u16 *) records) = maskedHeaderWord | (((int) ((records->packedFlags) & (0x7F))) | 1);
    }
    if ((flags & 4))
    {
        u32 __repair_or = ((int) ((records->packedFlags) & (0x7F))) | 2;
        *((u16 *) records) = ((int) ((*((u16 *) records)) & (0xFF80))) | __repair_or;
    }
    if ((flags & 8))
    {
      {
        u32 __repair_or = ((int) ((records->packedFlags) & (0x7F))) | 4;
        *((u16 *) records) = ((int) ((*((u16 *) records)) & (0xFF80))) | __repair_or;
      }
    }
    if ((flags & 0x10))
    {
      {
        u32 __repair_or = ((int) ((records->packedFlags) & (0x7F))) | 8;
        *((u16 *) records) = ((int) ((*((u16 *) records)) & (0xFF80))) | __repair_or;
      }
    }
    if ((flags & 0x20))
    {
      {
        u32 __repair_or = ((int) ((records->packedFlags) & (0x7F))) | 0x10;
        *((u16 *) records) = ((int) ((*((u16 *) records)) & (0xFF80))) | __repair_or;
      }
    }
    if ((flags & 0x40))
    {
      {
        u32 __repair_or = ((int) ((records->packedFlags) & (0x7F))) | 0x20;
        *((u16 *) records) = ((int) ((*((u16 *) records)) & (0xFF80))) | __repair_or;
      }
    }
    records->prefixSum = prefixSum;
    prefixSum += records->firstByte;
    records->streamWord = stream_read_s16(gLevelStream);
    records++;
    recordCount -= 1;
  }
  while (recordCount != 0);
}
