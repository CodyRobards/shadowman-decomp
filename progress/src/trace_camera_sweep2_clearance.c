typedef struct { f32 x, y, z; } CameraVec3;
typedef struct { u8 pad[0x1C]; f32 yaw; } CameraLayout;
typedef struct { u8 pad[0x78]; s32 traceResult; } TraceSweepState;
extern CameraLayout gCamera;
extern TraceSweepState gSweepState;
extern f32 gYawMatrix[3][3];
extern s32 gTraceMode;
void build_yaw_matrix(f32);
f32 trace_sweep(CameraVec3 *, CameraVec3 *, f32);

static inline void apply_yaw_matrix(CameraVec3 *out, CameraVec3 *in) {
    out->x = gYawMatrix[0][0] * in->x + gYawMatrix[0][1] * in->y + gYawMatrix[0][2] * in->z;
    out->y = gYawMatrix[1][0] * in->x + gYawMatrix[1][1] * in->y + gYawMatrix[1][2] * in->z;
    out->z = gYawMatrix[2][0] * in->x + gYawMatrix[2][1] * in->y + gYawMatrix[2][2] * in->z;
}

/**
 * Downward camera clearance probe used by update_camera_sweep_motion2 (in place of
 * get_camera_downward_trace) and by the input-bit-8 branch of update_camera_collision. Builds the yaw
 * matrix from the camera heading, rotates a hardcoded offset by it and adds the camera
 * position, then sweeps straight down (trace mode 3, radius 5.0). If that misses
 * (gSweepState.traceResult == 0) it retries from a second offset with radius 15.0. Returns
 * the second sweep's result if both miss, or a blocked constant if either hits. Callers
 * only test the result against zero.
 */
f32 trace_camera_sweep2_clearance(CameraVec3 *cameraPos) {
    CameraVec3 sweepStart;
    CameraVec3 sweepEnd;
    CameraVec3 offsetVec;
    f32 offsetY;
    f32 dropHeight;
    f32 secondSweepResult;

    build_yaw_matrix(gCamera.yaw);
    offsetY = *(f32 *)0x218634;
    offsetVec.y = offsetY;
    offsetVec.x = *(f32 *)0x218630;
    offsetVec.z = *(f32 *)0x218638;
    apply_yaw_matrix(&sweepStart, &offsetVec);
    sweepStart.x += cameraPos->x;
    sweepStart.y += cameraPos->y;
    sweepStart.z += cameraPos->z;
    dropHeight = *(f32 *)0x21863C;
    sweepEnd.x = sweepStart.x;
    sweepEnd.y = sweepStart.y - dropHeight;
    sweepEnd.z = sweepStart.z;
    gTraceMode = 3;
    trace_sweep(&sweepStart, &sweepEnd, 5.0f);
    if (gSweepState.traceResult == 0) {
        build_yaw_matrix(gCamera.yaw);
        offsetVec.x = *(f32 *)0x218640;
        offsetVec.y = offsetY;
        offsetVec.z = *(f32 *)0x218644;
        apply_yaw_matrix(&sweepStart, &offsetVec);
        sweepStart.x += cameraPos->x;
        sweepStart.y += cameraPos->y;
        sweepStart.z += cameraPos->z;
        sweepEnd.x = sweepStart.x;
        sweepEnd.y = sweepStart.y - dropHeight;
        sweepEnd.z = sweepStart.z;
        secondSweepResult = trace_sweep(&sweepStart, &sweepEnd, 15.0f);
        if (gSweepState.traceResult == 0) {
            return secondSweepResult;
        }
    }
    return *(f32 *)0x218648;
}
