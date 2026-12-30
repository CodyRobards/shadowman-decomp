typedef struct { f32 x, y, z; } Vec3;
typedef struct { s32 unk0; Vec3 pos; u8 pad10[0x24]; } Node;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Actor;
typedef struct {
    s32 unk0; Vec3 fwd; Vec3 side; s32 pad1C; f32 speed; s32 pad24;
    s16 cur; s16 next; s16 goal; s16 pad2E; Vec3 dest;
} Walker;
void turn_body_yaw_scaled(f32);
s32 set_walker_next_waypoint(void *, s32);
s16 find_nearest_visible_node(Vec3 *, f32);
extern Node *gNodes;
extern Actor *gBody;
extern Vec3 gCameraPos;
extern s16 gCameraGoalNode;

s32 steer_actor_toward_goal(Walker *r) {
    Vec3 d;
    Vec3 n;
    Vec3 up;
    Node *node;
    f32 dx, dy, dz;
    f32 bias, min, max, dot, turn;

    if (r->goal == -2) {
        r->goal = gCameraGoalNode = find_nearest_visible_node(&gCameraPos, 2000.0f);
    }
    bias = 1.0f;
    if (r->goal < 0) {
        return 0;
    }
    set_walker_next_waypoint(r, r->goal);
    if (r->cur == r->goal) {
        return 1;
    }
    node = (Node *)(r->next * sizeof(Node) + (s32)gNodes);
    dx = node->pos.x - gBody->pos.x;
    dy = node->pos.y - gBody->pos.y;
    dz = node->pos.z - gBody->pos.z;
    if (dx * dx + dy * dy + dz * dz < 13225.0f) {
        if (r->next == r->goal) {
            return 1;
        }
        r->cur = r->next;
        set_walker_next_waypoint(r, r->goal);
    }
    d.x = r->dest.x - gBody->pos.x;
    d.y = 0.0f;
    d.z = r->dest.z - gBody->pos.z;
    dot = d.x * d.x + d.z * d.z;
    if (dot != 0.0f) {
        dot = 1.0 / sqrt(dot);
        n.x = d.x * dot;
        n.y = 0.0f;
        n.z = d.z * dot;
        dot = r->fwd.x * n.x + r->fwd.z * n.z;
        min = 1.0f;
        turn = 16.0f - (dot + min) * 8.0f;
        turn *= 2.0f;
        if (turn > 16.0f) {
            turn = 16.0f;
        }
        if (!(turn < min) && turn < 8.0f) {
            turn = 8.0f;
        }
        max = min * 0.5f; r->speed = (dot + bias) * max;
        if (r->speed > 0.8f) {
            r->speed = 0.8f;
        }
        r->speed = 0.8f;
        dot = r->side.x * n.x + r->side.z * n.z;
        up.x = up.y = up.z = 0.0f;
        if (dot > 0.02f) {
            turn_body_yaw_scaled(turn);
        } else if (dot < -0.02f) {
            turn_body_yaw_scaled(-turn);
        }
    }
    return 0;
}
