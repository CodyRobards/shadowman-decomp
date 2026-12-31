typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x1C]; f32 yaw; u8 pad20[4]; Vec3f pos; } Player;
typedef struct { u8 pad0[0x14]; f32 speed; u8 pad18[0x20]; } CameraMotionInfo;
typedef struct {
    f32 radius;
    Vec3f start, direction, motion;
    u8 pad28[0x20];
    Vec3f end;
} Sweep;
void reset_contact_entry_count(void);
void begin_contact_query(Vec3f *, f32);
void sweep_with_collision_response(Sweep *, f32);
void build_yaw_matrix(f32);
void gather_camera_contacts(void);
extern f32 gYawMatrix[9];
extern CameraMotionInfo gCameraMotionTable[];
extern Sweep gCameraSweep;
extern s16 gCameraMotionId;
extern Player gCamera;
extern Vec3f gCameraOffset;

static inline void xform(f32 *out, f32 *vec, f32 *matrix)
{
    f32 x = vec[0];
    f32 y = vec[1];
    f32 z = vec[2];
    out[0] = x * matrix[0] + y * matrix[1] + z * matrix[2];
    out[1] = x * matrix[3] + y * matrix[4] + z * matrix[5];
    out[2] = x * matrix[6] + y * matrix[7] + z * matrix[8];
}

/**
 * Tries to move the camera by the given rise and forward reach: transforms the step by the camera yaw
 * (sign flipped for reverse motions), sweeps backwards a little then forwards through the level with
 * collision, and rolls the move back if the camera ends up far from where the sweep should have taken
 * it. On success accumulates the actual move into gCameraOffset and returns 1.
 */
s32 try_move_camera(f32 rise, f32 reach)
{
    Vec3f localStep;
    Vec3f worldStep;
    Vec3f oldPos;
    f32 movedX, movedY, movedZ;

    oldPos = gCamera.pos;
    localStep.x = 0.0f;
    localStep.y = 0.0f;
    localStep.z = reach;
    if (gCameraMotionTable[gCameraMotionId].speed < 0.0f) {
        localStep.z = -reach;
    }
    build_yaw_matrix(gCamera.yaw);
    xform((f32 *)&worldStep, (f32 *)&localStep, gYawMatrix);
    worldStep.y = rise;
    gCameraSweep.start.x = gCamera.pos.x;
    gCameraSweep.start.y = gCamera.pos.y;
    gCameraSweep.start.z = gCamera.pos.z;
    gCameraSweep.motion.x = -worldStep.x * 0.1f;
    gCameraSweep.motion.y = rise;
    gCameraSweep.motion.z = -worldStep.z * 0.1f;
    gCameraSweep.direction.x = gCameraSweep.motion.x;
    gCameraSweep.direction.y = gCameraSweep.motion.y;
    gCameraSweep.direction.z = gCameraSweep.motion.z;
    reset_contact_entry_count();
    begin_contact_query(&gCamera.pos, gCameraSweep.radius);
    gather_camera_contacts();
    sweep_with_collision_response(&gCameraSweep, 0.0f);
    gCamera.pos.x = gCameraSweep.end.x;
    gCamera.pos.y = gCameraSweep.end.y;
    gCamera.pos.z = gCameraSweep.end.z;
    gCameraSweep.start.x = gCamera.pos.x;
    gCameraSweep.start.y = gCamera.pos.y;
    gCameraSweep.start.z = gCamera.pos.z;
    gCameraSweep.motion.x = worldStep.x * 1.1f;
    gCameraSweep.motion.y = 0.0f;
    gCameraSweep.motion.z = worldStep.z * 1.1f;
    gCameraSweep.direction.x = gCameraSweep.motion.x;
    gCameraSweep.direction.y = gCameraSweep.motion.y;
    gCameraSweep.direction.z = gCameraSweep.motion.z;
    reset_contact_entry_count();
    begin_contact_query(&gCamera.pos, gCameraSweep.radius);
    gather_camera_contacts();
    sweep_with_collision_response(&gCameraSweep, 0.0f);
    gCamera.pos.x = gCameraSweep.end.x;
    gCamera.pos.y = gCameraSweep.end.y;
    gCamera.pos.z = gCameraSweep.end.z;
    movedX = gCamera.pos.x - oldPos.x;
    movedY = gCamera.pos.y - oldPos.y;
    movedZ = gCamera.pos.z - oldPos.z;
    if (fabsf(movedY - rise) > 20.0f || fabsf(movedX - worldStep.x) > 20.0f || fabsf(movedZ - worldStep.z) > 20.0f) {
        gCamera.pos = oldPos;
        return 0;
    }
    gCameraOffset.x += movedX;
    gCameraOffset.y += movedY;
    gCameraOffset.z += movedZ;
    return 1;
}
