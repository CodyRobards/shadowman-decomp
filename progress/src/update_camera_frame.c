s32 start_motion(s32 *, s32 *, s32, s16, s32, s32);
s32 start_camera_held_motion(void);
s32 update_camera_stick_motion(void);
s32 update_camera_ground_contact(void);
s32 start_underwater_camera_motions(void);
s32 pan_camera_with_stick(f32);
s32 try_snap_camera_yaw_to_target(void);
s32 update_camera_contact_motion(void);
s32 update_camera_underwater_motion(void);
extern f32 gStickYPos;
extern s32 gInputHeld;
extern s32 gCameraMotion, gCamera;

/**
 * Per-frame camera update, run from the frame's function table. First it
 * picks a slot-2 camera motion from the held buttons (0x62/0x63) and from
 * the stick Y position relative to the current motion (4 <-> 8), then runs
 * the rest of the camera pipeline in order: contact motion, stick motion,
 * stick pan, ground contact, underwater motion, underwater motion starts,
 * yaw snap to target, and the held-button motion starter. The goto/label
 * shape is kept because the compiler builds the original block order from it.
 */
void update_camera_frame(void) {
    s32 motionId;
    s32 nextMotionId;
    u8 *motionState;

    if (gInputHeld & 0x01800020) {
        if (gInputHeld & 0x800004) {
            motionId = 0x62;
            start_motion(&gCamera, &gCameraMotion, motionId, 0xA, 0x4B, 2);
            goto skip1;
        }
        if (gInputHeld & 0x01000008) {
            motionId = 0x63;
            start_motion(&gCamera, &gCameraMotion, motionId, 0xA, 0x4B, 2);
            goto skip1;
        }
        goto skip1;
    l1:
        start_motion(&gCamera, &gCameraMotion, motionId, 0xA, 0x4B, 2);
    skip1:
        ;
    }
    motionState = (u8 *) &gCameraMotion;
    if (*(s16 *) (motionState + 4) == 4) {
        if (gStickYPos < *(f32 *) 0x21844C) {
            nextMotionId = 8;
            start_motion(&gCamera, &gCameraMotion, nextMotionId, *(s16 *) ((u8 *) &gCameraMotion + 0x16), 0, 2);
        }
    } else if (*(s16 *) ((u8 *) &gCameraMotion + 4) == 8 && gStickYPos > *(f32 *) 0x218450) {
        nextMotionId = 4;
        start_motion(&gCamera, &gCameraMotion, nextMotionId, *(s16 *) ((u8 *) &gCameraMotion + 0x16), 0, 2);
    }
    update_camera_contact_motion();
    update_camera_stick_motion();
    pan_camera_with_stick(*(f32 *) 0x218454);
    update_camera_ground_contact();
    update_camera_underwater_motion();
    start_underwater_camera_motions();
    try_snap_camera_yaw_to_target();
    start_camera_held_motion();
}
