extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Obj;
extern char gCameraTransform[];
extern s32 gTraceMode;
extern f32 trace_sweep(Vec3 *, Vec3 *, f32);

/**
 * Checks both legs of the camera's forward path with trace_sweep and
 * returns 1 when clear. target = camera position (matrix - 0x34, pos at
 * +0x24) plus the camera-matrix rotation of offset (0, constY, constZ);
 * waypoint takes the camera x/z with target's y. Sweeps camera ->
 * waypoint, then waypoint -> target (gTraceMode 3); either hit returns 0.
 * The three float constants are ROM words at 0x21856C/70/74.
 */
s32 camera_path_clear(void) {
    Vec3 offset;
    Vec3 target;
    Vec3 waypoint;
    Vec3 *offsetPtr = &offset;
    f32 (*matrix)[3] = (f32 (*)[3])(((char *)&gCameraMatrix));
    Obj *camera;
    f32 traceRadius;
    f32 clearValue;

    offset.x = 0.0f;
    offset.y = *(f32 *)0x21856C;
    offset.z = *(f32 *)0x218570;
    target.x = offsetPtr->y * matrix[0][1] + offsetPtr->z * matrix[0][2];
    target.y = offsetPtr->y * matrix[1][1] + offsetPtr->z * matrix[1][2];
    target.z = offsetPtr->y * matrix[2][1] + offsetPtr->z * matrix[2][2];
    traceRadius = *(f32 *)0x218574;
    clearValue = offset.x;
    camera = (Obj *)((char *)matrix - 0x34);
    gTraceMode = 3;
    waypoint.x = camera->pos.x;
    waypoint.z = camera->pos.z;
    target.x += camera->pos.x;
    target.y += camera->pos.y;
    target.z += camera->pos.z;
    waypoint.y = target.y;
    if (trace_sweep((Vec3 *)((char *)matrix - 0x10), &waypoint, traceRadius) != clearValue) {
        return 0;
    }
    if (trace_sweep(&waypoint, &target, traceRadius) == clearValue) {
        return 1;
    }
    return 0;
}
