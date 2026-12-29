typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x1C]; f32 yaw; u8 pad20[4]; Vec3f pos; } Player;
typedef struct { u8 pad0[0x14]; f32 speed; u8 pad18[0x20]; } AnimInfo;
typedef struct {
    f32 radius;
    Vec3f start, direction, motion;
    u8 pad28[0x20];
    Vec3f end;
} Sweep;
void func_80234CDC(void);
void func_80234CE8(Vec3f *, f32);
void func_8023567C(Sweep *, f32);
void buildYawMatrix(f32);
void func_802657F8(void);
extern f32 gYawMatrix[9];
extern AnimInfo D_8003A4F4[];
extern Sweep gCameraSweep;
extern s16 gCameraMotionId;
extern Player gCamera;
extern Vec3f gCameraOffset;

static inline void xform(f32 *dst, f32 *v, f32 *m)
{
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    dst[0] = x * m[0] + y * m[1] + z * m[2];
    dst[1] = x * m[3] + y * m[4] + z * m[5];
    dst[2] = x * m[6] + y * m[7] + z * m[8];
}

s32 try_move_camera(f32 rise, f32 reach)
{
    Vec3f local;
    Vec3f step;
    Vec3f old;
    f32 dx, dy, dz;

    old = gCamera.pos;
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = reach;
    if (D_8003A4F4[gCameraMotionId].speed < 0.0f) {
        local.z = -reach;
    }
    buildYawMatrix(gCamera.yaw);
    xform((f32 *)&step, (f32 *)&local, gYawMatrix);
    step.y = rise;
    gCameraSweep.start.x = gCamera.pos.x;
    gCameraSweep.start.y = gCamera.pos.y;
    gCameraSweep.start.z = gCamera.pos.z;
    gCameraSweep.motion.x = -step.x * 0.1f;
    gCameraSweep.motion.y = rise;
    gCameraSweep.motion.z = -step.z * 0.1f;
    gCameraSweep.direction.x = gCameraSweep.motion.x;
    gCameraSweep.direction.y = gCameraSweep.motion.y;
    gCameraSweep.direction.z = gCameraSweep.motion.z;
    func_80234CDC();
    func_80234CE8(&gCamera.pos, gCameraSweep.radius);
    func_802657F8();
    func_8023567C(&gCameraSweep, 0.0f);
    gCamera.pos.x = gCameraSweep.end.x;
    gCamera.pos.y = gCameraSweep.end.y;
    gCamera.pos.z = gCameraSweep.end.z;
    gCameraSweep.start.x = gCamera.pos.x;
    gCameraSweep.start.y = gCamera.pos.y;
    gCameraSweep.start.z = gCamera.pos.z;
    gCameraSweep.motion.x = step.x * 1.1f;
    gCameraSweep.motion.y = 0.0f;
    gCameraSweep.motion.z = step.z * 1.1f;
    gCameraSweep.direction.x = gCameraSweep.motion.x;
    gCameraSweep.direction.y = gCameraSweep.motion.y;
    gCameraSweep.direction.z = gCameraSweep.motion.z;
    func_80234CDC();
    func_80234CE8(&gCamera.pos, gCameraSweep.radius);
    func_802657F8();
    func_8023567C(&gCameraSweep, 0.0f);
    gCamera.pos.x = gCameraSweep.end.x;
    gCamera.pos.y = gCameraSweep.end.y;
    gCamera.pos.z = gCameraSweep.end.z;
    dx = gCamera.pos.x - old.x;
    dy = gCamera.pos.y - old.y;
    dz = gCamera.pos.z - old.z;
    if (fabsf(dy - rise) > 20.0f || fabsf(dx - step.x) > 20.0f || fabsf(dz - step.z) > 20.0f) {
        gCamera.pos = old;
        return 0;
    }
    gCameraOffset.x += dx;
    gCameraOffset.y += dy;
    gCameraOffset.z += dz;
    return 1;
}
