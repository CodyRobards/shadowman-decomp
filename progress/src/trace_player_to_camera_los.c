typedef struct { u8 pad0[0x40]; u8 weaponIndex; } PlayerWeaponIndex;
typedef struct { u8 pad0[0x30]; f32 traceHeightOffset; u8 pad1[0x6C - 0x34]; } WeaponTraceInfo;
extern S_D_80075568_Layout gCamera;
extern ShadowmanActorBody *gBody;
extern PlayerWeaponIndex *gActor;
extern WeaponTraceInfo gWeaponInfo[];
#define CAMERA_TRACE_Y_OFFSET (*(f32 *)0x21526C)
#define BODY_TRACE_Y_OFFSET (*(f32 *)0x215270)
extern u8 gTraceResultByte;
void trace_line_of_sight(f32 *, f32 *, f32, s32);

/**
 * Checks the line of sight between the player and the camera: traces a
 * sphere (radius 1.0, mode 3) from the body position, raised by the
 * current weapon's trace height offset plus a constant, to the camera
 * position raised by a constant, and returns the low byte of the trace
 * result (gTraceResult). The caller (player update case 10) compares it
 * against 1. The two height constants live in the unloaded data segment
 * at 0x21526C/0x215270, so they are read through their absolute addresses.
 */
u8 trace_player_to_camera_los(void)
{
    f32 cameraPoint[3];
    f32 bodyPoint[3];

    cameraPoint[0] = gCamera.pos.x;
    cameraPoint[1] = gCamera.pos.y + CAMERA_TRACE_Y_OFFSET;
    cameraPoint[2] = gCamera.pos.z;
    bodyPoint[0] = gBody->position[0];
    bodyPoint[1] = gBody->position[1] + gWeaponInfo[gActor->weaponIndex].traceHeightOffset + BODY_TRACE_Y_OFFSET;
    bodyPoint[2] = gBody->position[2];
    trace_line_of_sight(bodyPoint, cameraPoint, 1.0f, 3);
    return gTraceResultByte;
}
