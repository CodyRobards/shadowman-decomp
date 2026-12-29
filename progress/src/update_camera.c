typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 pad0[0xC];
    f32 xC, x10, x14;
    s32 x18;
    u8 pad1C[8];
    f32 x24, x28, x2C;
    u8 pad30[4];
    f32 m[3][3];
} Obj;
typedef struct { u8 pad[0x30]; u8 *x30; } Cam;
typedef struct { u8 pad[8]; s32 x8; u8 padC[0xC]; s32 x18; } Flags;
typedef struct { u8 pad[4]; f32 y; u8 pad8[8]; } Ent16;
typedef struct { u8 pad[0x1C]; Ent16 *x1C; } Mdl;
typedef struct { u8 pad[8]; u16 x8; } Idx;
typedef struct { u8 pad[0x78]; s32 x78; u8 pad7C[0x10]; Mdl *x8C; Idx *x90; } Player;

#define K(a) (*(f32 *)(a))

void update_water_impulse(void);
void update_underwater_camera_motions(void);
void start_motion(void *, void *, s32, s32, s32, s32);
void pan_camera_with_stick(f32);
void trace_line_mode1(V3 *, V3 *, f32);
f32 fabsf(f32);
extern s16 D_80044EC6;
extern Obj gCamera;
extern Cam gCameraMotion;
extern s32 gInputHeld;
extern s32 gInputPressed;
extern Flags gActorSlots;
extern s32 D_8002DBD8;
extern f32 D_8003ACE8;
extern f32 gWaterLevel;
extern Player gSweepState;
extern Mdl *gActiveModel;
extern s32 gMotionAccum;
extern s32 gGroundContactState;
extern s32 D_80044E90;

static inline void rotYZ(V3 *out, V3 *in, f32 (*m)[3]) {
    out->x = in->y * m[0][1] + in->z * m[0][2];
    out->y = in->y * m[1][1] + in->z * m[1][2];
    out->z = in->y * m[2][1] + in->z * m[2][2];
}

/**
 * Performs one frame of camera update: it clears the camera's per-frame flag, refreshes the water
 * impulse and the underwater camera motions, and restarts the default camera motion while the reset
 * input is free. It then picks a pan rate from which actor slots are occupied, forcing the matching
 * turn input bit for the duration of the pan call, and sweeps a probe line across the water surface in
 * front of the camera. When the probe runs over the sweep state's model it raises the probe and traces
 * again, and on a clear result it resets the camera motion, zeroes the camera's positional offsets and
 * clear
 */
void update_camera(void) {
    Player *sweep;
    V3 from;
    V3 to;
    f32 zero;
    f32 radius;
    f32 val;
    s32 held;

    gCamera.x18 = 0;
    if (D_80044EC6 == 0) update_water_impulse();
    update_underwater_camera_motions();
    if (!(gInputHeld & 1)) start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
    if (gActorSlots.x8 != 0) {
        if (gActorSlots.x18 != 0) {
            pan_camera_with_stick(K(0x218774));
            D_8003ACE8 = K(0x218778);
        } else {
            goto common;
        }
    } else if (gActorSlots.x18 != 0) {
    common:
        held = gInputHeld;
        if (D_8002DBD8 != 0) {
            if (!(held & 4)) {
                if (!(held & 8)) gInputHeld = held | 4;
                pan_camera_with_stick(K(0x21877C));
                D_8003ACE8 = K(0x218780);
                gInputHeld = held;
            } else {
                pan_camera_with_stick(K(0x218784));
                D_8003ACE8 = K(0x218788);
            }
        } else if (!(held & 8)) {
            if (!(held & 4)) gInputHeld = held | 8;
            pan_camera_with_stick(K(0x21878C));
            D_8003ACE8 = K(0x218790);
            gInputHeld = held;
        } else {
            pan_camera_with_stick(K(0x218794));
            D_8003ACE8 = K(0x218798);
        }
    } else {
        pan_camera_with_stick(K(0x21879C));
        D_8003ACE8 = K(0x2187A0);
    }
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = K(0x2187A4);
    rotYZ(&to, &from, gCamera.m);
    radius = K(0x2187A8);
    zero = from.x;
    from.z = gCamera.x2C;
    from.x = gCamera.x24;
    from.y = to.y = gWaterLevel + K(0x2187AC);
    to.x += from.x;
    to.z += from.z;
    trace_line_mode1(&from, &to, radius);
    sweep = &gSweepState;
    if (sweep->x78 != 0) {
        gActiveModel = sweep->x8C;
        if (fabsf(((Ent16 *)((u8 *)sweep->x8C->x1C + (sweep->x90->x8 << 4)))->y) < K(0x2187B0)) {
            to.y += K(0x2187B4);
            from.y += K(0x2187B4);
            trace_line_mode1(&from, &to, radius);
            if (sweep->x78 == 0) {
                u8 *camera = gCameraMotion.x30;
                f32 distance = K(0x2187B8);
                gMotionAccum = 0;
                gCamera.xC = zero;
                gCamera.x10 = zero;
                gCamera.x14 = zero;
                *(f32 *)(camera + 0x410) = zero;
                *(f32 *)(gCameraMotion.x30 + 0x3D8) = distance;
                start_motion(&gCamera, &gCameraMotion, 0x11, 0xA, 0, 2);
                gGroundContactState = 0;
                D_80044E90 = 0;
                gCamera.x10 *= K(0x2187BC);
            }
        }
    }
    if (gInputPressed & 0x80) start_motion(&gCamera, &gCameraMotion, 0x28, 0xA, 0, 2);
}

