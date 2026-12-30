extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad00[0x8C];
    s32 model;
    s32 sweepObject;
} SweepState;

typedef struct {
    u8 pad00[0x1C];
    f32 yaw;
    u8 pad20[4];
    Vec3 pos;
} CameraState;

extern SweepState gSweepState;
extern s32 gActorSlots[];
/* Same address as gActorSlots[6] (second slot busy), kept as its own
 * symbol: folding it into the slots struct changes register allocation. */
extern s32 D_8002DBE8;
extern s32 gFrameTicks;
extern s32 gActiveModel;
extern s32 gInputHeld;
extern u8 gCameraPos[];
extern u8 gCamera[];
extern u8 gCameraMotion[];

void start_motion(void *, void *, s32, s32, s32, s32);
s32 update_contact_camera_effects(void);
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
f32 get_object_longest_edge_yaw(s32);
f32 trace_camera_sweep2_clearance(Vec3 *);

/**
 * Second sweep-motion camera update (tuning constants and input bit 8
 * differ from update_camera_sweep_motion). Probes from the raised camera
 * position along the camera matrix with a line trace; when the trace hits
 * and a sweep object is active, eases the camera yaw toward the object's
 * heading angle over the frame ticks, wrapping the error. Then starts
 * camera motions 0x1A/0x12 when the downward trace, held input, or actor
 * slot states call for them.
 */
void update_camera_sweep_motion2(void)
{
    volatile f32 rayStart[3];
    f32 rayEnd[3];
    volatile f32 *startPtr;
    f32 probeY;
    f32 offsetY;
    f32 offsetZ;
    u8 *matrixBytes;
    u8 *cameraBytes;
    u8 *cameraPosBytes;
    f32 traceDist;
    f32 rotatedX;
    f32 rotatedY;
    f32 rotatedZ;
    f32 startX;
    SweepState *sweep;
    s32 i;
    f32 wrapThreshold;
    f32 wrapPeriod;
    f32 wrapLow;
    f32 smoothFactor;
    f32 angleDelta;
    f32 curYaw;
    s32 *actorSlots;

    startPtr = rayStart;
    probeY = *(f32 *)0x218664;
    rayStart[0] = 0.0f;
    rayStart[1] = probeY;
    rayStart[2] = *(f32 *)0x218668;
    offsetY = startPtr[1];
    offsetZ = startPtr[2];
    matrixBytes = ((u8 *)&gCameraMatrix);
    rotatedX = offsetY * *(f32 *)(matrixBytes + 4) + offsetZ * *(f32 *)(matrixBytes + 8);
    rotatedY = offsetY * *(f32 *)(matrixBytes + 0x10) + offsetZ * *(f32 *)(matrixBytes + 0x14);
    cameraBytes = matrixBytes - 0x34;
    rotatedZ = offsetY * *(f32 *)(matrixBytes + 0x1C) + offsetZ * *(f32 *)(matrixBytes + 0x20);
    rayEnd[0] = rotatedX;
    rayEnd[1] = rotatedY;
    rayEnd[2] = rotatedZ;
    startX = rayStart[0];
    rayEnd[0] = rotatedX + ((CameraState *)cameraBytes)->pos.x;
    rayEnd[1] = rotatedY + ((CameraState *)cameraBytes)->pos.y;
    rayEnd[2] = rotatedZ + ((CameraState *)cameraBytes)->pos.z;
    *(Vec3 *)rayStart = *(Vec3 *)(matrixBytes - 0x10);
    ((f32 *)rayStart)[1] += probeY;
    traceDist = trace_line_mode1((Vec3 *)startPtr, (Vec3 *)rayEnd, 1.0f);
    sweep = &gSweepState;
    gActiveModel = sweep->model;
    if ((sweep->sweepObject != 0) && (traceDist != startX)) {
        i = 0;
        if (gFrameTicks > 0) {
            wrapThreshold = *(f32 *)0x21866C;
            wrapPeriod = *(f32 *)0x218670;
            wrapLow = *(f32 *)0x218674;
            smoothFactor = *(f32 *)0x218678;
            do {
                angleDelta = get_object_longest_edge_yaw(gSweepState.sweepObject);
                curYaw = ((CameraState *)cameraBytes)->yaw;
                angleDelta -= curYaw;
                if (wrapThreshold < angleDelta) {
                    angleDelta -= wrapPeriod;
                }
                if (angleDelta < wrapLow) {
                    angleDelta += wrapPeriod;
                }
                i++;
                ((CameraState *)cameraBytes)->yaw = curYaw + angleDelta * smoothFactor;
            } while (i < gFrameTicks);
        }
    }
    cameraPosBytes = gCameraPos;
    if (trace_camera_sweep2_clearance((Vec3 *)cameraPosBytes) == 0.0f) {
        start_motion(cameraPosBytes - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (!(gInputHeld & 8)) {
        start_motion(cameraPosBytes - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    actorSlots = gActorSlots;
    if (actorSlots[2] != 0 && actorSlots[6] != 0) {
        start_motion(cameraPosBytes - 0x24, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
    if (actorSlots[2] != 0 || D_8002DBE8 != 0) {
        start_motion(gCamera, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (update_contact_camera_effects() == 0) {
        start_motion(gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
}
