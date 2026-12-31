typedef struct { f32 x, y, z; } CameraVec3;
/* Camera object: world position at +0x24, rotation matrix at +0x34. */
typedef struct {
    u8 pad00[0x24];
    CameraVec3 pos;
    u8 pad30[4];
    f32 m[3][3];
} CameraObject;
/* Camera-contact config at gContacts (+0x10C..): a local-space probe offset
 * (x, y, z) that is rotated by the camera matrix, and the length of the
 * downward floor probe below that point. */
typedef struct { u8 pad[0x10C]; f32 localOffsetX, localOffsetY; s32 localOffsetZ; f32 dropLength; } ContactsConfig;
/* Sweep result written by trace_sweep into gSweepState; the word at +0x78
 * is set when the downward probe found something. */
typedef struct { u8 pad[0x78]; s32 resultFlag; } SweepResult;

void transform_vector(f32, f32, s32, CameraVec3 *, void *);
s32 start_motion(void *, void *, s32, s32, s32, s32);
void trace_sweep(CameraVec3 *, CameraVec3 *, f32);
extern CameraVec3 D_218548;
extern ContactsConfig gContacts;
extern SweepResult gSweepState;
extern u8 *D_8006A5A0;
extern s32 gTraceMode;
extern s32 gCameraMotion;
extern CameraObject gCamera;

/**
 * Probes downward from a point offset from the camera (the contacts offset
 * rotated into world space) to check for floor/ground under the camera,
 * and retries the probe shifted by a fixed forward offset when the first
 * probe found nothing. Whenever the path below the camera is clear (or,
 * when the sweep did report something, the pointed-to flags byte lacks
 * bits 0x22), restarts camera motion 0x12 in slot 2. Called by
 * update_camera_clearance and the alternate camera update update_camera_collision.
 */
void sweep_camera_floor(void)
{
    CameraVec3 fromPoint;
    CameraVec3 toPoint;
    CameraVec3 forwardOffset;
    CameraVec3 rotatedForward;
    f32 sweepRadius;
    ContactsConfig *contacts = &gContacts;
    SweepResult *result;
    f32 (*cameraMatrix)[3] = gCamera.m;

    transform_vector(contacts->localOffsetX, contacts->localOffsetY, contacts->localOffsetZ, &fromPoint, cameraMatrix);
    fromPoint.x += gCamera.pos.x;
    fromPoint.y += gCamera.pos.y;
    fromPoint.z += gCamera.pos.z;
    toPoint = fromPoint;
    toPoint.y -= contacts->dropLength + *(f32 *)0x218554;
    sweepRadius = *(f32 *)0x218558;
    gTraceMode = 0x13;
    trace_sweep(&fromPoint, &toPoint, sweepRadius);
    result = &gSweepState;
    if (result->resultFlag == 0) {
        forwardOffset = D_218548;
        rotatedForward.x = forwardOffset.x * cameraMatrix[0][0] + forwardOffset.y * cameraMatrix[0][1] + forwardOffset.z * cameraMatrix[0][2];
        rotatedForward.y = forwardOffset.x * cameraMatrix[1][0] + forwardOffset.y * cameraMatrix[1][1] + forwardOffset.z * cameraMatrix[1][2];
        rotatedForward.z = forwardOffset.x * cameraMatrix[2][0] + forwardOffset.y * cameraMatrix[2][1] + forwardOffset.z * cameraMatrix[2][2];
        fromPoint.x += rotatedForward.x;
        fromPoint.y += rotatedForward.y;
        fromPoint.z += rotatedForward.z;
        toPoint.x += rotatedForward.x;
        toPoint.y += rotatedForward.y;
        toPoint.z += rotatedForward.z;
        gTraceMode = 0x13;
        trace_sweep(&fromPoint, &toPoint, sweepRadius);
    }
    if (result->resultFlag == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
    if (result->resultFlag != 0) {
        if (!(D_8006A5A0[1] & 0x22)) {
            start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        }
    }
}
