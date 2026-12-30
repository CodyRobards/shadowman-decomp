typedef struct CameraMotionEntry {
    u8 pad_00[4];
    u16 flags;
    u8 pad_06[0x38 - 6];
} CameraMotionEntry;

typedef struct CameraMotionState {
    s16 slot0Motion;
    s16 slot1Motion;
    s16 slot2Motion;
    u8 pad_06[0x28];
    s16 field_2E;
    CameraMotionEntry *motionEntries;
} CameraMotionState;

extern CameraMotionState gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_action_motion(void);
void start_camera_held_motion(void);
void update_camera_ground_contact(void);
void start_camera_button_motions(void);
void update_camera_contact_motion(void);
s32 camera_object_scan_is_clear(void);
void update_camera_underwater_motion(void);

/**
 * Per-frame camera motion update, run from the frame's function table.
 * When slot 0 or slot 1 holds a motion whose entry (in the 0x38-byte entry
 * table at +0x30) has flag bit 1 set, it (re)starts slot-2 motion 0x5E.
 * When the s16 field at +0x2E has reached 0xC9 and
 * camera_object_scan_is_clear() reports no flagged object, it starts
 * slot-2 motion 1 with argument 0x96. It then runs the action, button,
 * held, contact, ground-contact and underwater camera updates in order.
 */
void update_camera_motions_from_active_slots(void) {
    if (gCameraMotion.slot0Motion != -1 && (gCameraMotion.motionEntries[gCameraMotion.slot0Motion].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x5E, 0xA, 0x28, 2);
    }
    if (gCameraMotion.slot1Motion != -1 && (gCameraMotion.motionEntries[gCameraMotion.slot1Motion].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x5E, 0xA, 0x28, 2);
    }
    if (gCameraMotion.field_2E >= 0xC9 && camera_object_scan_is_clear() != 0) {
        start_motion(gCamera, &gCameraMotion, 1, 0xA, 0x96, 2);
    }
    update_camera_action_motion();
    start_camera_button_motions();
    start_camera_held_motion();
    update_camera_contact_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
