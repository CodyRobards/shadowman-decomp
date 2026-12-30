extern f32 gSweepState[];

/* A level BSP node's axis bounds, as stored at +0xE (internal nodes) or
 * +0xC (leaf nodes) in the node record: per axis a low and a high s16. */
typedef struct {
    s16 minX, maxX, minY, maxY, minZ, maxZ;
} SweepBounds;

/* BSP cull test used by sweep_level_bsp while sweeping the level: the two
 * sweep boxes kept in gSweepState as floats are box A (mins at [10..12],
 * maxes at [16..18]) and box B (mins at [13..15], maxes at [19..21]). For
 * each axis, the node's low bound is rejected when it is greater than both
 * of box B's limits and its high bound when it is less than both of box
 * A's limits; returns 0 on the first rejection, else 1 (the node may
 * overlap the sweep, so its triangles/children are visited). */
s32 sweep_test_bounds(SweepBounds *bounds) {
    f32 coord;
    coord = (f32)bounds->minX;
    if (gSweepState[13] < coord && gSweepState[19] < coord) return 0;
    coord = (f32)bounds->maxX;
    if (coord < gSweepState[10] && coord < gSweepState[16]) return 0;
    coord = (f32)bounds->minY;
    if (gSweepState[14] < coord && gSweepState[20] < coord) return 0;
    coord = (f32)bounds->maxY;
    if (coord < gSweepState[11] && coord < gSweepState[17]) return 0;
    coord = (f32)bounds->minZ;
    if (gSweepState[15] < coord && gSweepState[21] < coord) return 0;
    coord = (f32)bounds->maxZ;
    if (coord < gSweepState[12] && coord < gSweepState[18]) return 0;
    return 1;
}
