extern s32 gInputHeld;
extern s32 D_8003AE38;
extern char gCameraMotion[];
extern struct { char pad[0x18]; f32 f18; } gCamera;
void start_motion(void *, void *, int, int, int, int);
void maybe_spawn_camera_joint_particle(int);
void start_camera_surface_motion(void);
void update_camera_from_input(f32);
extern s32 gUnderwater;

/**
 * Per-frame update of the swimming camera object. When the vertical input bits (1/2) are not held, the
 * camera pitch field at +0x18 drifts back toward its centre value in fixed steps (outside a deadband)
 * and D_8003AE38 is set to a constant float; while they are held D_8003AE38 is zeroed. It then applies
 * directional input, starts the surface motion above water and motion 0x2B while input bit 0x80 is
 * held, and randomly (1 in 16) spawns an ambient particle at the camera-motion joint.
 */
void update_camera_motion_and_particles(void) {
    if (!(gInputHeld & 3)) {
        s32 pitchOffsetFromCenter = (s32)(gCamera.f18 - *(f32 *)0x21873C);
        if (pitchOffsetFromCenter >= 4) {
            gCamera.f18 = gCamera.f18 - *(f32 *)0x218740;
        } else if (pitchOffsetFromCenter < -3) {
            gCamera.f18 = gCamera.f18 + *(f32 *)0x218744;
        }
        *(f32 *)&D_8003AE38 = *(f32 *)0x218748;
    } else {
        D_8003AE38 = 0;
    }
    update_camera_from_input(*(f32 *)0x21874C);
    if (gUnderwater == 0) {
        start_camera_surface_motion();
    }
    if (gInputHeld & 0x80) {
        start_motion(&gCamera, gCameraMotion, 0x2B, 0xA, 0x28, 2);
    }
    maybe_spawn_camera_joint_particle(0x10);
}

