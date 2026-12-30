extern s32 gLevelStream;
u8 stream_read_u8(s32);
s16 stream_read_s16(s32);
f32 stream_read_f32(s32);

/**
 * Read count DBOX records from the level stream into the array at records
 * (the array the level loader stores at gCurrentLevel+0xC, count at
 * gCurrentLevel+0x22): for each 0x1C-byte record, read a u8 into the first
 * short, an s16 into the second, then six floats. Part of loading a level,
 * called from the level loader for the 'DBOX' chunk.
 */
void stream_level_dboxes(LevelDboxRecord *records, s32 count)
{
    do {
        records->unk00 = stream_read_u8(gLevelStream);
        records->unk02 = stream_read_s16(gLevelStream);
        records->values[0] = stream_read_f32(gLevelStream);
        records->values[1] = stream_read_f32(gLevelStream);
        records->values[2] = stream_read_f32(gLevelStream);
        records->values[3] = stream_read_f32(gLevelStream);
        records->values[4] = stream_read_f32(gLevelStream);
        records->values[5] = stream_read_f32(gLevelStream);
        records++;
    } while (--count);
}
