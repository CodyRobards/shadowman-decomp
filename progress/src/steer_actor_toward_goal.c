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

/**
 * Steers the actor body toward the walker's goal node and reports
 * arrival. A goal of -2 means the nearest node visible from the camera
 * (within 2000 units), cached in gCameraGoalNode; a negative goal means
 * no destination. When the body gets within 115 units of the next
 * waypoint node it advances to it (arriving if that was the goal), then
 * turns toward walker->dest at a rate based on how directly the body
 * faces it and sets the walk speed. Returns 1 when the goal is reached.
 */
s32 steer_actor_toward_goal(Walker *walker) {
    Vec3 toDest;
    Vec3 dirToDest;
    Vec3 zeroVec;
    Node *nextNode;
    f32 dx, dy, dz;
    f32 bias, minTurn, speedScale, dotXZ, turnAmount;

    if (walker->goal == -2) {
        walker->goal = gCameraGoalNode = find_nearest_visible_node(&gCameraPos, 2000.0f);
    }
    bias = 1.0f;
    if (walker->goal < 0) {
        return 0;
    }
    set_walker_next_waypoint(walker, walker->goal);
    if (walker->cur == walker->goal) {
        return 1;
    }
    nextNode = (Node *)(uintptr_t)(walker->next * sizeof(Node) + (s32)gNodes);
    dx = nextNode->pos.x - gBody->pos.x;
    dy = nextNode->pos.y - gBody->pos.y;
    dz = nextNode->pos.z - gBody->pos.z;
    if (dx * dx + dy * dy + dz * dz < 13225.0f) {
        if (walker->next == walker->goal) {
            return 1;
        }
        walker->cur = walker->next;
        set_walker_next_waypoint(walker, walker->goal);
    }
    toDest.x = walker->dest.x - gBody->pos.x;
    toDest.y = 0.0f;
    toDest.z = walker->dest.z - gBody->pos.z;
    dotXZ = toDest.x * toDest.x + toDest.z * toDest.z;
    if (dotXZ != 0.0f) {
        dotXZ = 1.0 / sqrt(dotXZ);
        dirToDest.x = toDest.x * dotXZ;
        dirToDest.y = 0.0f;
        dirToDest.z = toDest.z * dotXZ;
        dotXZ = walker->fwd.x * dirToDest.x + walker->fwd.z * dirToDest.z;
        minTurn = 1.0f;
        turnAmount = 16.0f - (dotXZ + minTurn) * 8.0f;
        turnAmount *= 2.0f;
        if (turnAmount > 16.0f) {
            turnAmount = 16.0f;
        }
        if (!(turnAmount < minTurn) && turnAmount < 8.0f) {
            turnAmount = 8.0f;
        }
        speedScale = minTurn * 0.5f; walker->speed = (dotXZ + bias) * speedScale;
        if (walker->speed > 0.8f) {
            walker->speed = 0.8f;
        }
        walker->speed = 0.8f;
        dotXZ = walker->side.x * dirToDest.x + walker->side.z * dirToDest.z;
        zeroVec.x = zeroVec.y = zeroVec.z = 0.0f;
        if (dotXZ > 0.02f) {
            turn_body_yaw_scaled(turnAmount);
        } else if (dotXZ < -0.02f) {
            turn_body_yaw_scaled(-turnAmount);
        }
    }
    return 0;
}
