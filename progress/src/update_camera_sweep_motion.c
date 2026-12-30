extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad00[0x8C];
    s32 unk8C;
    s32 unk90;
} S_D_8006A510;

extern S_D_8006A510 gSweepState;
extern s32 gActorSlots[];
extern s32 D_8002DBE8;
extern s32 gFrameTicks;
extern s32 gActiveModel;
extern s32 gInputHeld;
extern u8 gCameraTransform[];
extern u8 gCameraPos[];
extern u8 gCamera[];
extern u8 gCameraMotion[];

void start_motion();
s32 update_contact_camera_effects();
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
f32 get_object_longest_edge_yaw();
f32 get_camera_downward_trace();

/**
 * Camera mode handler (dispatched through a pointer). Transforms a fixed offset by gCameraMatrix and
 * traces it; on a hit with an active sweep it eases a matrix element toward get_sweep_angle() over
 * gFrameTicks, then starts a camera motion (0x1A/0x12) based on the downward trace, input, actor slots
 * and contact effects.
 */
void update_camera_sweep_motion(void)
{
    volatile f32 offsetVec[3];
    f32 targetVec[3];
    volatile f32 *offsetVecPtr;
    f32 offsetConstY;
    f32 offsetY;
    f32 offsetZ;
    u8 *cameraMatrix;
    u8 *matrixMinus34;
    u8 *cameraPos;
    f32 traceResult;
    f32 rotatedX;
    f32 rotatedY;
    f32 rotatedZ;
    f32 startOffsetX;
    S_D_8006A510 *sweep;
    s32 tick;
    f32 wrapHigh;
    f32 wrapPeriod;
    f32 wrapLow;
    f32 blendFactor;
    f32 angleDelta;
    f32 currentValue;
    s32 *actorSlots;

    offsetVecPtr = offsetVec;
    offsetConstY = *(f32 *)0x21864C;
    offsetVec[0] = 0.0f;
    offsetVec[1] = offsetConstY;
    offsetVec[2] = *(f32 *)0x218650;
    offsetY = offsetVecPtr[1];
    offsetZ = offsetVecPtr[2];
    cameraMatrix = ((u8 *)&gCameraMatrix);
    rotatedX = offsetY * *(f32 *)(cameraMatrix + 4) + offsetZ * *(f32 *)(cameraMatrix + 8);
    rotatedY = offsetY * *(f32 *)(cameraMatrix + 0x10) + offsetZ * *(f32 *)(cameraMatrix + 0x14);
    matrixMinus34 = cameraMatrix - 0x34;
    rotatedZ = offsetY * *(f32 *)(cameraMatrix + 0x1C) + offsetZ * *(f32 *)(cameraMatrix + 0x20);
    targetVec[0] = rotatedX;
    targetVec[1] = rotatedY;
    targetVec[2] = rotatedZ;
    startOffsetX = offsetVec[0];
    targetVec[0] = rotatedX + *(f32 *)(matrixMinus34 + 0x24);
    targetVec[1] = rotatedY + *(f32 *)(matrixMinus34 + 0x28);
    targetVec[2] = rotatedZ + *(f32 *)(matrixMinus34 + 0x2C);
    *(Vec3 *)offsetVec = *(Vec3 *)(cameraMatrix - 0x10);
    ((f32 *)offsetVec)[1] += offsetConstY;
    traceResult = trace_line_mode1((Vec3 *)offsetVecPtr, (Vec3 *)targetVec, 1.0f);
    sweep = &gSweepState;
    gActiveModel = sweep->unk8C;
    if ((sweep->unk90 != 0) && (traceResult != startOffsetX)) {
        tick = 0;
        if (gFrameTicks > 0) {
            wrapHigh = *(f32 *)0x218654;
            wrapPeriod = *(f32 *)0x218658;
            wrapLow = *(f32 *)0x21865C;
            blendFactor = *(f32 *)0x218660;
            do {
                angleDelta = get_object_longest_edge_yaw(gSweepState.unk90);
                currentValue = *(f32 *)(matrixMinus34 + 0x1C);
                angleDelta -= currentValue;
                if (wrapHigh < angleDelta) {
                    angleDelta -= wrapPeriod;
                }
                if (angleDelta < wrapLow) {
                    angleDelta += wrapPeriod;
                }
                tick++;
                *(f32 *)(matrixMinus34 + 0x1C) = currentValue + angleDelta * blendFactor;
            } while (tick < gFrameTicks);
        }
    }
    cameraPos = gCameraPos;
    if (get_camera_downward_trace(cameraPos) == 0.0f) {
        start_motion(cameraPos - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (!(gInputHeld & 4)) {
        start_motion(cameraPos - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    actorSlots = gActorSlots;
    if (actorSlots[2] != 0 && actorSlots[6] != 0) {
        start_motion(cameraPos - 0x24, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
    if (actorSlots[2] != 0 || D_8002DBE8 != 0) {
        start_motion(gCamera, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (update_contact_camera_effects() == 0) {
        start_motion(gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
}

