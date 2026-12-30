typedef struct { char pad[0x18]; f32 f; } S;
extern S gCamera;
extern f32 gFrameDelta;
void update_camera_from_input(f32);
void spawn_camera_joint_particles(s32);

void func_802CCD30(void) {
    f32 v = gCamera.f;
    gCamera.f = v + (*(f32 *)0x218768 - v) * gFrameDelta * *(f32 *)0x21876C;
    update_camera_from_input(*(f32 *)0x218770);
    spawn_camera_joint_particles(5);
}

