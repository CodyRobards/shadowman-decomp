typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad1[0x38 - 6]; } Ent;
/* Camera motion state: slot0Motion/slot1Motion/slot2Motion (+0x00/+0x02/+0x04,
 * the per-slot current motion ids start_motion writes) and the motion entry
 * table (+0x30, 0x38-byte entries; bit 1 of the entry flags at +4 marks an
 * entry usable as a slot motion). */
typedef struct Ctl { s16 slot0Motion; s16 slot1Motion; s16 slot2Motion; u8 pad[0x2A]; Ent *motionEntries; } Ctl;

extern Ctl gCameraMotion;
extern char gCamera[];

void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_action_motion(void);
void start_camera_held_motion(void);
void update_camera_ground_contact(void);
void start_camera_button_motions(void);
void update_camera_contact_motion(void);
void update_camera_underwater_motion(void);

/* A slot counts as inactive when it holds no motion (-1) or its motion
 * entry lacks flag bit 1. */
#define SLOT0_INACTIVE (gCameraMotion.slot0Motion == -1 || !(gCameraMotion.motionEntries[gCameraMotion.slot0Motion].flags & 2))
#define SLOT1_INACTIVE (gCameraMotion.slot1Motion == -1 || !(gCameraMotion.motionEntries[gCameraMotion.slot1Motion].flags & 2))

/**
 * Per-frame camera motion update. If both slot 0 and slot 1 are inactive it
 * starts slot-2 motion 0 and skips the rest this frame. Otherwise it keeps a
 * slot-2 fallback motion running (0x60 when slot 0 is inactive, 0x5F when
 * slot 1 is), then runs the action, button, held, contact, ground-contact
 * and underwater camera motion updates.
 */
void update_camera_motions(void) {
    if (SLOT0_INACTIVE && SLOT1_INACTIVE) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
        return;
    }
    if (SLOT0_INACTIVE) {
        if (gCameraMotion.slot2Motion != 0x60) {
            start_motion(gCamera, &gCameraMotion, 0x60, 0xA, 0x28, 2);
        }
    }
    if (SLOT1_INACTIVE && gCameraMotion.slot2Motion != 0x5F) {
        start_motion(gCamera, &gCameraMotion, 0x5F, 0xA, 0x28, 2);
    }
    update_camera_action_motion();
    start_camera_button_motions();
    start_camera_held_motion();
    update_camera_contact_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
