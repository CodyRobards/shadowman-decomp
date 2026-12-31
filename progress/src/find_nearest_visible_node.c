typedef struct { f32 key; s16 val; s16 pad; } NearItem;
typedef struct { s32 unk0; f32 x; f32 y; f32 z; u8 pad[0x24]; } NearObj;
void heap_sort_by_key(u32, NearItem *);
s32 trace_line_of_sight(f32 *, f32 *, f32, s32);
s32 get_node_count();
extern NearObj *gNodes;
extern s32 gSweepState[];

/**
 * Finds the nearest node to pos within radius (compared as squared distance, with a vertical band
 * check) that has a clear line of sight from pos, checking candidates nearest-first after a heap sort
 * by distance. Returns the node index, or -1 if there is no candidate or no visible node. Used by
 * actor steering/waypoint code to pick a visible navigation node.
 */
s16 find_nearest_visible_node(f32 *pos, f32 radius)
{
    NearItem heap[76];
    f32 targetPos[3];
    NearItem *p;
    NearItem *first;
    NearItem *end;
    NearObj *node;
    s32 nodeCount;
    s32 i;
    u16 n;
    f32 dx, dy, dz, dist;

    if (gNodes != 0) {
        radius *= radius;
        p = &heap[1];
        first = p;
        end = &heap[75];
        nodeCount = get_node_count();
        i = nodeCount;
        node = &gNodes[nodeCount - 1];
        if (i != 0) {
            f32 c1 = 50.0f;
            f32 c2 = -150.0f;
            f32 c3 = 150.0f;
            do {
                i--;
                dy = pos[1] - (node->y + c1);
                if (c2 < dy && dy < c3) {
                    dx = pos[0] - node->x;
                    dz = pos[2] - node->z;
                    dist = dx * dx + dy * dy + dz * dz;
                    if (dist < radius) {
                        if (end < p) {
                            goto done;
                        }
                        p->key = dist;
                        p->val = i;
                        p++;
                    }
                }
                node--;
            } while (i != 0);
        }
    done:
        n = p - first;
        if (n != 0) {
            heap_sort_by_key(n - 1, heap);
            p = first;
            do {
                node = &gNodes[p->val];
                targetPos[0] = node->x;
                targetPos[1] = node->y + 100.0f;
                targetPos[2] = node->z;
                trace_line_of_sight(pos, targetPos, 1.0f, 3);
                if (gSweepState[0x1E] == 0) {
                    if (nodeCount < p->val) {
                        return -1;
                    }
                    return p->val;
                }
                n--;
                p++;
            } while (n != 0);
        }
    }
    return -1;
}
