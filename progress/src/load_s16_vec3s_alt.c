/* Current-level record: only the format flag at +0x30 is read here;
 * bit 0 says the alternate points store z in the fourth streamed word. */
typedef struct { char pad[0x30]; u8 flag; char pad2[3]; } LevelInfo;
typedef struct { s16 x; s16 y; s16 z; } S16Vec3;
s16 stream_read_s16(s32);
extern LevelInfo gLevels[];
extern s32 gLevelStream;
extern s32 gLevelId;

/**
 * Loads count model points in the alternate s16 format from the level
 * stream (load_model_parts picks this when the model entry's
 * useAltPoints flag is set, instead of load_s16_vec3s). Each point
 * streams four s16 words: x and y are the first two, and z is the
 * fourth when the current level's flag bit 0 is set, otherwise the
 * third; the unused word is read and discarded.
 */
void load_s16_vec3s_alt(S16Vec3 *points, s32 count) {
    s16 third;
    s16 fourth;

    do {
        points->x = stream_read_s16(gLevelStream);
        points->y = stream_read_s16(gLevelStream);
        third = stream_read_s16(gLevelStream);
        fourth = stream_read_s16(gLevelStream);
        if (gLevels[gLevelId].flag & 1) {
            points->z = fourth;
        } else {
            points->z = third;
        }
        points++;
        count -= 1;
    } while (count != 0);
}
