s32 stream_read_s16(s32);
extern s32 gLevelStream;

/* One delta-encoded position triple: three u16 components (model vertices). */
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} DeltaVec3U16;

/**
 * Reads `count` delta-encoded position triples from the level stream into
 * `vectors` (used for model vertex positions). Each streamed s16 triple is
 * added to a running x/y/z sum starting at zero, so the stream stores only
 * the step from the previous point; the running sum, truncated to u16, is
 * stored per component.
 */
void load_delta_vec3s(DeltaVec3U16 *vectors, s32 count) {
    u16 runningX, runningY, runningZ;

    runningX = runningY = runningZ = 0;
    do {
        count--;
        vectors->x = runningX + stream_read_s16(gLevelStream);
        vectors->y = runningY + stream_read_s16(gLevelStream);
        vectors->z = runningZ + stream_read_s16(gLevelStream);
        runningX = vectors->x;
        runningY = vectors->y;
        runningZ = vectors->z;
        vectors++;
    } while (count != 0);
}
