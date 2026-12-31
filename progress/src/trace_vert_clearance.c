typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x1C]; f32 yaw; } PlayerYaw;
typedef struct { u8 pad[0x78]; s32 hit; } SweepHit;
extern PlayerYaw gCamera;
extern SweepHit gSweepState;
extern f32 gYawMatrix[3][3];
extern s32 gTraceMode;
void build_yaw_matrix(f32);
f32 trace_sweep(Vec3 *, Vec3 *, f32);

static inline void rotateByYawMatrix(Vec3 *out, Vec3 *in) {
    out->x = gYawMatrix[0][0] * in->x + gYawMatrix[0][1] * in->y + gYawMatrix[0][2] * in->z;
    out->y = gYawMatrix[1][0] * in->x + gYawMatrix[1][1] * in->y + gYawMatrix[1][2] * in->z;
    out->z = gYawMatrix[2][0] * in->x + gYawMatrix[2][1] * in->y + gYawMatrix[2][2] * in->z;
}

/**
 * Probes downward from a yaw-relative point near pos to test vertical clearance.
 * A short probe (radius 5) runs first; if it misses, a second probe at a
 * different yaw-relative offset (radius 15) runs and its trace distance is
 * returned. If either probe hits, the fallback constant at 0x218610 is
 * returned instead. Used by the camera update to decide whether vertical
 * camera motion is blocked.
 */
f32 trace_vert_clearance(Vec3 *pos) {
    Vec3 top;
    Vec3 bottom;
    Vec3 offset;
    f32 sharedY;
    f32 dropHeight;
    f32 clearance;

    build_yaw_matrix(gCamera.yaw);
    sharedY = *(f32 *)0x2185FC;
    offset.y = sharedY;
    offset.x = *(f32 *)0x2185F8;
    offset.z = *(f32 *)0x218600;
    rotateByYawMatrix(&top, &offset);
    top.x += pos->x;
    top.y += pos->y;
    top.z += pos->z;
    dropHeight = *(f32 *)0x218604;
    bottom.x = top.x;
    bottom.y = top.y - dropHeight;
    bottom.z = top.z;
    gTraceMode = 3;
    trace_sweep(&top, &bottom, 5.0f);
    if (gSweepState.hit == 0) {
        build_yaw_matrix(gCamera.yaw);
        offset.x = *(f32 *)0x218608;
        offset.y = sharedY;
        offset.z = *(f32 *)0x21860C;
        rotateByYawMatrix(&top, &offset);
        top.x += pos->x;
        top.y += pos->y;
        top.z += pos->z;
        bottom.x = top.x;
        bottom.y = top.y - dropHeight;
        bottom.z = top.z;
        clearance = trace_sweep(&top, &bottom, 15.0f);
        if (gSweepState.hit == 0) {
            return clearance;
        }
    }
    return *(f32 *)0x218610;
}
