/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

typedef struct {
    u8 pad00[8];
    s32 unk08;
    u8 pad0C[0xC];
    s32 unk18;
} ActorSlotWords;

typedef struct {
    u8 pad00[0x18];
    s32 unk18;
} CameraWord18;

extern int gCameraPitch;
s32 start_motion();
s32 update_water_impulse();
s32 pan_camera_with_stick(f32);
s32 update_underwater_camera_motions();
s32 func_802CD63C();
s32 start_motion(void *, char *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern char gActorSlots[];
extern char gCameraMotion[];
extern char gCamera[];

/* Updates the underwater camera motions, pans the camera with the stick at a
 * speed scale picked from the two actor-slot words (+8/+0x18), clears the
 * camera word at +0x18, updates the water impulse, then starts camera
 * motions 0x24-0x28 from the held/pressed buttons. */
void handle_underwater_camera_input(void) {
    ActorSlotWords *slot;
    CameraWord18 *camera;
    f32 panSpeedScale;
    update_underwater_camera_motions();
    slot = (ActorSlotWords *)gActorSlots;
    if (slot->unk08 != 0) {
        if (slot->unk18 != 0) {
            panSpeedScale = *(f32 *)0x2187F0;
        } else {
            panSpeedScale = *(f32 *)0x2187F4;
        }
    } else if (slot->unk18 != 0) {
        panSpeedScale = *(f32 *)0x2187F4;
    } else {
        panSpeedScale = *(f32 *)0x2187F8;
    }
    pan_camera_with_stick(panSpeedScale);
    camera = (CameraWord18 *)gCamera;
    camera->unk18 = 0;
    update_water_impulse();
    if (gInputHeld & 1) {
        start_motion(camera, gCameraMotion, 0x24, 0xA, 0x50, 2);
        return;
    } else if (gInputHeld & 2) {
        start_motion(gCamera, gCameraMotion, 0x25, 0xA, 0x50, 2);
        return;
    }
    if ((gInputHeld & 4)) {
        if ((gInputHeld & 0x20)) {
            start_motion(gCamera, gCameraMotion, 0x26, 0xA, 0x50, 2);
        }
    }
    if (gInputHeld & 0x800000) {
        start_motion(gCamera, gCameraMotion, 0x26, 0xA, 0x50, 2);
    }
    if ((gInputHeld & 8)) {
        if ((gInputHeld & 0x20)) {
            start_motion(gCamera, gCameraMotion, 0x27, 0xA, 0x50, 2);
        }
    }
    if (gInputHeld & 0x01000000) {
        start_motion(gCamera, gCameraMotion, 0x27, 0xA, 0x50, 2);
    }
    if (gInputPressed & 0x80) {
        start_motion(gCamera, gCameraMotion, 0x28, 0xA, 0, 2);
    }
}
