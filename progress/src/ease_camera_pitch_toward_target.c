typedef struct { char pad[0x18]; f32 pitch; } S;
extern S gCamera;
extern f32 gFrameDelta;
void update_camera_from_input(f32);
void spawn_camera_joint_particles(s32);

/**
 * Eases the camera pitch (gCamera+0x18) toward the ROM constant at 0x218768,
 * scaled by the frame delta and the rate at 0x21876C, then applies held stick
 * input scaled by the constant at 0x218770 and spawns ambient particles at the
 * camera-motion joints. Dispatched through a pointer table, like the other
 * camera-mode updates next to it.
 */
void ease_camera_pitch_toward_target(void) {
    f32 currentPitch = gCamera.pitch;
    gCamera.pitch = currentPitch + (*(f32 *)0x218768 - currentPitch) * gFrameDelta * *(f32 *)0x21876C;
    update_camera_from_input(*(f32 *)0x218770);
    spawn_camera_joint_particles(5);
}
