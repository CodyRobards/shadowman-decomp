typedef struct { f32 x, y, z; } Vec761;
typedef struct { s32 unk0; Vec761 pos; u8 pad10[0x24]; } Rec761;
typedef struct { f32 key; s16 val; } Item761;
typedef struct { char pad[0x78]; s32 unk78; } State761;
extern Rec761 *gNodes;
extern State761 gSweepState;
s32 trace_line_of_sight(Vec761 *, Vec761 *, f32, s32);
void heap_sort_by_key_2(u32, Item761 *);
s32 get_node_count(void);

/**
 * Finds the nearest node to position within radius whose raised position (+100 Y) is visible from
 * position: candidates within a vertical band are heap-sorted by squared distance and line-of-sight
 * checked nearest-first (trace length 10.0f). Returns the node index, or -1 if none is visible. A
 * second copy of find_nearest_visible_node used for the camera goal node and actor attack targeting
 * (radius 2000.0f).
 */
s32 find_visible_node_within_range(Vec761 *position, f32 radius) {
    Item761 items[76];
    Vec761 targetPos;
    Item761 *p;
    Item761 *first;
    Item761 *last;
    Rec761 *node;
    s32 nodeCount;
    s32 index;
    u16 candidateCount;
    f32 dx, dy, dz, dist;

    if (gNodes != 0) {
        radius *= radius;
        p = &items[1];
        first = p;
        last = &items[75];
        nodeCount = get_node_count();
        index = nodeCount;
        node = &gNodes[nodeCount - 1];
        if (index != 0) {
            f32 k1 = *(f32 *)0x214294;
            f32 k2 = *(f32 *)0x214298;
            f32 k3 = *(f32 *)0x21429C;
            do {
                f32 temp;
                index--;
                dy = position->y;
                dy -= (node->pos.y);
                dy += k1;
                if (dy > k2 && dy < k3) {
                    do { dy *= dy;
                    dx = position->x - node->pos.x;
                    dx *= dx;
                    dz = position->z - node->pos.z;
                    dz *= dz; } while (0);
                    dist = dx + dy + dz;
                    if (dist < radius) {
                        if (p > last) break;
                        p->key = dist;
                        p->val = index;
                        p++;
                    }
                }
                node--;
            } while (index != 0);
        }
        candidateCount = (u32)((u8 *)p - (u8 *)first) / sizeof(Item761);
        if (candidateCount != 0) {
            heap_sort_by_key_2(candidateCount - 1, items);
            {
                p = first;
                do {
                    node = &gNodes[p->val];
                    targetPos.x = node->pos.x;
                    targetPos.y = node->pos.y + 100.0f;
                    targetPos.z = node->pos.z;
                    trace_line_of_sight(position, &targetPos, 10.0f, 3);
                    candidateCount--;
                    if (gSweepState.unk78 == 0) {
                        if (p->val > nodeCount) return -1;
                        return p->val;
                    }
                    p++;
                } while (candidateCount != 0);
            }
        }
    }
    return -1;
}
