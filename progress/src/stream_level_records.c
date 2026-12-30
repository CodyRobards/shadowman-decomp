extern s32 gLevelStream;
u16 stream_read_s16(s32);
u8 stream_read_u8(s32);

/* One 0x28-byte level record as read from the level stream (the entries in
 * the array at gCurrentLevel+8 that allocate_level_entry_masks walks):
 *   maskBytes    +0x20 zeroed here, later filled with the per-entry mask
 *   centreX/Y/Z  +0x18/+0x1A/+0x1C read from the stream
 *   minX..maxZ   +0x0C..0x16 derived as centre -/+ half-extent per axis */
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
} LevelStreamRecord;

/**
 * Read count level records from the level stream into the array at records:
 * for each 0x28-byte record, zero its mask pointer (+0x20), read two s16
 * values, a centre triple and one more s16, read three half-extents and
 * derive the per-axis min/max bounds (centre -/+ half-extent), then read
 * three flag bytes. Part of loading a level (called from the level loader).
 */
void stream_level_records(LevelStreamRecord *records, s32 count)
{
  u16 halfExtentX, halfExtentY, halfExtentZ;
  do {
    records->maskBytes = 0;
    records->unk2 = stream_read_s16(gLevelStream);
    records->unk0 = stream_read_s16(gLevelStream);
    records->centreX = stream_read_s16(gLevelStream);
    records->centreY = stream_read_s16(gLevelStream);
    records->centreZ = stream_read_s16(gLevelStream);
    records->unk1E = stream_read_s16(gLevelStream);
    halfExtentX = stream_read_s16(gLevelStream);
    halfExtentY = stream_read_s16(gLevelStream);
    halfExtentZ = stream_read_s16(gLevelStream);
    records->minX = records->centreX - halfExtentX;
    records->maxX = records->centreX + halfExtentX;
    records->minY = records->centreY - halfExtentY;
    records->maxY = records->centreY + halfExtentY;
    records->minZ = records->centreZ - halfExtentZ;
    records->maxZ = records->centreZ + halfExtentZ;
    records->byte0A = stream_read_u8(gLevelStream);
    records->byte0B = stream_read_u8(gLevelStream);
    records->byte24 = stream_read_u8(gLevelStream);
    records++;
  } while (--count);
}
