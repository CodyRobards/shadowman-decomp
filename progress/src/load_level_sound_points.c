typedef struct { f32 x, y, z; } SoundPoint;
SoundPoint *mem_block_alloc_zeroed();
s32 stream_seek_to();
void spawn_sound_task_at_point();
void play_sound_at();
u32 random_next(void);
s32 stream_read_u8();
s16 stream_read_s16();
s32 stream_read_u32();
extern u32 gSoundGroupIndex;
extern s32 gSoundPointsOffset;
extern s32 gLevelStream;

/**
 * Loads the sound points placed in this level, if it has any.
 *
 * The level stream is seeked to the sound-point table (gSoundPointsOffset;
 * -1 means the level has none). The table starts with a count and one
 * unused word, followed by that many entries of 12-byte positions in a
 * freshly zeroed block. Each entry also sets the current sound group from
 * the stream, then spawns its sound: type 0 plays a fixed sound at the
 * point, and type 1 picks one sound at random from a short list and spawns
 * it with the entry's extra parameters. The previous sound group is
 * restored at the end.
 */
void load_level_sound_points(void) {
    s16 pointCount;
    SoundPoint *point;
    u8 savedGroup;
    u8 choiceCount;
    u8 chosenIndex;
    s16 soundParam;
    u8 soundParamByte;
    u32 *groupPtr;

    if (gSoundPointsOffset != -1) {
        stream_seek_to(gLevelStream, gSoundPointsOffset, 0);
        pointCount = stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        groupPtr = &gSoundGroupIndex;
        savedGroup = ((u8 *)groupPtr)[3];
        point = mem_block_alloc_zeroed(pointCount * 12, 2, 0);
        while (--pointCount != -1) {
            gSoundGroupIndex = stream_read_u8(gLevelStream);
            point->x = stream_read_u32(gLevelStream);
            point->y = stream_read_u32(gLevelStream);
            point->z = stream_read_u32(gLevelStream);
            switch (stream_read_u8(gLevelStream)) {
            case 0:
                play_sound_at(point, 0x7F, stream_read_s16(gLevelStream));
                break;
            case 1:
                choiceCount = stream_read_u8(gLevelStream);
                soundParam = stream_read_s16(gLevelStream);
                soundParamByte = stream_read_u8(gLevelStream);
                chosenIndex = (s32)random_next() % choiceCount;
                while (--choiceCount != 0xFF) {
                    if (choiceCount == chosenIndex) {
                        spawn_sound_task_at_point(point, stream_read_s16(gLevelStream), soundParam, soundParamByte);
                    } else {
                        stream_read_s16(gLevelStream);
                    }
                }
                break;
            }
            point++;
        }
        gSoundGroupIndex = savedGroup;
    }
}
