/* One s16 triple read from the level stream (a 3-component s16 point/index). */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} S16Vec3;

s16 stream_read_s16(s32);
extern s32 gLevelStream;

/**
 * Read count s16 triples from the current level stream (gLevelStream)
 * into out, three stream_read_s16 calls per entry in x, y, z order.
 * Like the original, this is a do-while: the body runs once even when
 * count is 0. The do-while(0) wrappers are load-bearing for the
 * matching instruction scheduling and stay as written.
 */
void load_s16_vec3s(S16Vec3 *out, s32 count) {
    S16Vec3 *entry = out;
    s32 remaining = count;

    do {
        do { do { remaining -= 1;
        entry->x = stream_read_s16(gLevelStream);
        entry->y = stream_read_s16(gLevelStream);
        entry->z = stream_read_s16(gLevelStream); } while (0);
        entry++; } while (0);
    } while (remaining != 0);
}
