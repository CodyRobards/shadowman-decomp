typedef struct { f32 x, y, z; } V;
typedef struct { s32 unk0; V pos; char pad[0x24]; } E;
extern E *gNodes;
f32 trace_collision(V *, V *, f32);

/**
 * Find the nearest node in `list` (count_in node ids) that can be
 * reached from `origin` by a clear collision trace.
 *
 * The search starts from origin raised by a fixed height offset,
 * walks the list backwards, and considers nodes whose height is
 * within a tolerance band of the raised origin and whose horizontal
 * (XZ) distance beats the best so far (initialised from a constant).
 * A candidate only counts if trace_collision to the node position
 * raised by another fixed offset returns 0. Returns the winning
 * node id, or -1 if none qualifies.
 *
 * The numeric addresses below are genuine game data constants in
 * the 0x100000 segment; they are kept as absolute addresses because
 * that segment is not yet mapped as named globals.
 */
s16 find_nearest_reachable_node(V *origin, s16 *list, s16 count_in) {
    s16 count;
    V pos;
    V target;
    V nodePos;
    f32 best;
    f32 dist;
    f32 dx, dz;
    s16 result = -1;
    count = count_in;

    pos = *origin;
    pos.y += *(f32 *)0x102028;
    best = ((struct { char pad[0x2024]; volatile f32 value; } *)0x100000)->value;
    while (count != 0) {
        count--;
        nodePos.x = gNodes[list[count]].pos.x;
        nodePos.y = gNodes[list[count]].pos.y;
        nodePos.z = gNodes[list[count]].pos.z;
        if (__builtin_fabs(pos.y - nodePos.y) < *(f64 *)0x102030) {
            dx = pos.x - nodePos.x;
            dz = pos.z - nodePos.z;
            dist = dx * dx + dz * dz;
            if (dist < best) {
                target.x = nodePos.x;
                target.y = nodePos.y + *(f32 *)0x102038;
                target.z = nodePos.z;
                if (trace_collision(&pos, &target, 10.0f) == 0.0f) {
                    best = dist;
                    result = list[count];
                }
            }
        }
    }
    return result;
}
