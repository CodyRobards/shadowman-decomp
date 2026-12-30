typedef struct { s16 pad0; s16 pad2; char pad[0x2C]; struct { char p[4]; u16 flags; char q[0x32]; } *tab; } S518;
extern S518 gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_action_motion(void);
void start_camera_held_motion(void);
void update_camera_ground_contact(void);
void start_camera_button_motions(void);
void update_camera_contact_motion(void);
void update_camera_underwater_motion(void);

void update_camera_frame_motions(void) {
    if (gCameraMotion.pad0 != -1 && (gCameraMotion.tab[gCameraMotion.pad0].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x5F, 10, 0x28, 2);
    }
    if (gCameraMotion.pad2 != -1 && (gCameraMotion.tab[gCameraMotion.pad2].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x60, 10, 0x28, 2);
    }
    update_camera_action_motion();
    start_camera_button_motions();
    start_camera_held_motion();
    update_camera_contact_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}

