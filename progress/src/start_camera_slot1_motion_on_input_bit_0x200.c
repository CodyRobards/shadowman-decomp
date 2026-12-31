typedef struct { u8 pad[4]; u16 flags; u8 pad2[0x32]; } CameraMotionEntry;
typedef struct { u8 pad[4]; s16 slot2MotionId; u8 pad2[0x2A]; CameraMotionEntry *motionEntries; } CameraMotionState;
extern s32 gInputPressed;
extern CameraMotionState gCameraMotion;
extern char gCamera[];
extern u8 gEffectChannel1Index;
void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * Slot-1 counterpart of start_camera_slot0_motion_on_input_bit_0x100: while
 * effect channel 1 is idle (its index is 0), a newly pressed input bit 0x200
 * starts camera slot-1 motion 0xE5 at frame 0xA with argument 0x14, or
 * motion 0xE3 with argument 0 when flag bit 2 of the current motion entry
 * (indexed by slot2MotionId) is clear.
 */
void start_camera_slot1_motion_on_input_bit_0x200(void) {
    if (gEffectChannel1Index == 0) {
        if (gCameraMotion.motionEntries[gCameraMotion.slot2MotionId].flags & 4) {
            if (gInputPressed & 0x200) {
                start_motion(gCamera, &gCameraMotion, 0xE5, 0xA, 0x14, 1);
            }
        } else if (gInputPressed & 0x200) {
            start_motion(gCamera, &gCameraMotion, 0xE3, 0xA, 0, 1);
        }
    }
}
