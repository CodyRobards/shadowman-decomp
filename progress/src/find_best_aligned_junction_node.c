typedef struct { f32 x, y, z; } Vec3;
typedef struct { u32 mask; Vec3 pos; u8 pad10[0x14]; s32 link[4]; } PathNode;
typedef struct { u8 pad0[0x18]; Vec3 rot; Vec3 pos; } Actor;
extern PathNode *gNodes;
extern Actor *gBody;
f32 yaw_between_points(Vec3 *, Vec3 *);
s32 func_80292588(s32);
f32 fabsf(f32);
s32 find_best_aligned_junction_node(s32 arg0) {
    u32 i = 0;
    s32 best = arg0;
    s32 n;
    f32 angle;
    f32 bestAngle = 180.0f;
    Vec3 pos;

    n = gNodes[arg0].link[0];
    for (; n != -1 && i < 4; i++, n = gNodes[arg0].link[i]) {
        if (!(gNodes[arg0].mask & (1 << i))) {
            pos.x = gNodes[n].pos.x;
            pos.y = gNodes[n].pos.y;
            pos.z = gNodes[n].pos.z;
            angle = gBody->rot.y - yaw_between_points(&gBody->pos, &pos);
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            if (angle > 180.0f) {
                angle = fabsf(angle - 360.0f);
            }
            if (func_80292588(n) >= 2 && angle <= bestAngle) {
                best = n;
                bestAngle = fabsf(angle);
            }
        }
    }
    return best;
}
