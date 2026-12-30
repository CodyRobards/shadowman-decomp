extern s32 gLevelStream;
u16 stream_read_s16(s32);

/* One 0x22-byte level BSP node record read from the level stream (the array
 * stored at gCurrentLevel+4 by the level loader, count at gCurrentLevel+0x1E):
 *   centreX/Y/Z  +0x1A/+0x1C/+0x1E read from the stream
 *   minX..maxZ   +0x0E..0x18 derived as centre -/+ half-extent per axis */
typedef struct {
  u16 unk0, unk2, unk4;
  u16 pad6[4];
  u16 minX, maxX, minY, maxY, minZ, maxZ;
  u16 centreX, centreY, centreZ;
  u16 unk20;
} LevelBspNode;

/**
 * Read count level BSP node records from the level stream into the array at
 * nodes: for each 0x22-byte node, read two s16 values, a centre triple and
 * one more s16, read three half-extents, read one more s16, then derive the
 * per-axis min/max bounds (centre -/+ half-extent). Part of loading a level
 * (called from the level loader).
 */
void stream_level_bsp_nodes(LevelBspNode *nodes, s32 count)
{
  u16 halfExtentX, halfExtentY, halfExtentZ;
  do {
    nodes->unk2 = stream_read_s16(gLevelStream);
    nodes->unk4 = stream_read_s16(gLevelStream);
    nodes->centreX = stream_read_s16(gLevelStream);
    nodes->centreY = stream_read_s16(gLevelStream);
    nodes->centreZ = stream_read_s16(gLevelStream);
    nodes->unk20 = stream_read_s16(gLevelStream);
    halfExtentX = stream_read_s16(gLevelStream);
    halfExtentY = stream_read_s16(gLevelStream);
    halfExtentZ = stream_read_s16(gLevelStream);
    nodes->unk0 = stream_read_s16(gLevelStream);
    nodes->minX = nodes->centreX - halfExtentX;
    nodes->maxX = nodes->centreX + halfExtentX;
    nodes->minY = nodes->centreY - halfExtentY;
    nodes->maxY = nodes->centreY + halfExtentY;
    nodes->minZ = nodes->centreZ - halfExtentZ;
    nodes->maxZ = nodes->centreZ + halfExtentZ;
    nodes++;
  } while (--count);
}
