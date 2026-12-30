typedef struct { s32 slot0Enabled; char pad[0x12]; s16 slot0State; } S;
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_axis_speeds_from_input(void);
void update_camera_velocity_motion(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern S gContacts;
extern s32 gCameraMotion;
extern s32 gCamera;

/**
 * Updates the camera's velocity-driven motion for this frame. When
 * contact slot 0 is enabled and its state word at +0x16 is nonzero, it
 * runs the velocity motion update and starts a slot-2 camera motion:
 * 0x91 when input bits 0x24 are both held or bit 0x800000 is held, and
 * 0xBA otherwise. It then always updates the camera axis speeds from
 * the held input and the underwater camera motion.
 */
void update_camera_contact_velocity_motion(void) {
    if (gContacts.slot0Enabled != 0 && gContacts.slot0State != 0) {
        update_camera_velocity_motion();
        if ((gInputHeld & 0x24) == 0x24) {
            start_motion(&gCamera, &gCameraMotion, 0x91, 0xA, 0x14, 2);
        } else if (gInputHeld & 0x800000) {
            start_motion(&gCamera, &gCameraMotion, 0x91, 0xA, 0x14, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0xBA, 0xA, 0x14, 2);
        }
    }
    update_camera_axis_speeds_from_input();
    update_camera_underwater_motion();
}
