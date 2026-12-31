typedef struct { f32 x, y, z; } Vec3;
typedef struct { u32 mask; Vec3 pos; u8 pad10[0x14]; s32 link[4]; } PathNode;
typedef struct { u8 pad0[0x18]; Vec3 rot; Vec3 pos; } Actor;
extern PathNode *gNodes;
extern Actor *gBody;
f32 yaw_between_points(Vec3 *, Vec3 *);
s32 count_node_links(s32);
f32 fabsf(f32);
/**
 * Walks node's unmasked links (up to 4); for each neighbour that is a junction (degree >= 2 via
 * count_node_links), computes the absolute yaw difference from the body's facing, normalised to 0..180
 * degrees, and keeps the smallest. Returns that neighbour id, or node itself if none qualifies.
 */
s32 find_best_aligned_junction_node(s32 arg0) {
    u32 i = 0;
    s32 best = arg0;
    s32 n;
    f32 yawDiff;
    f32 bestAngle = 180.0f;
    Vec3 pos;

    n = gNodes[arg0].link[0];
    for (; n != -1 && i < 4; i++, n = gNodes[arg0].link[i]) {
        if (!(gNodes[arg0].mask & (1 << i))) {
            pos.x = gNodes[n].pos.x;
            pos.y = gNodes[n].pos.y;
            pos.z = gNodes[n].pos.z;
            yawDiff = gBody->rot.y - yaw_between_points(&gBody->pos, &pos);
            if (yawDiff < 0.0f) {
                yawDiff += 360.0f;
            }
            if (yawDiff > 360.0f) {
                yawDiff -= 360.0f;
            }
            if (yawDiff > 180.0f) {
                yawDiff = fabsf(yawDiff - 360.0f);
            }
            if (count_node_links(n) >= 2 && yawDiff <= bestAngle) {
                best = n;
                bestAngle = fabsf(yawDiff);
            }
        }
    }
    return best;
}
