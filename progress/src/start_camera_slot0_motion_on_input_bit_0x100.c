extern s32 gInputPressed;
extern u8 gCameraMotion[];
extern u8 gCameraPos[];
void init_effect_channel(s32, s32);
void reset_mark_count(void);
void play_indexed_sound(void *, s32);
void start_motion(void *, void *, s32, s32, s32, s32);

/* One 0x38-byte entry of the camera motion-entry table (at gCameraMotion+0x30);
 * the word at +4 carries per-motion flags, bit 2 choosing the slot variants. */
typedef struct { u8 pad[4]; u16 flags; u8 pad2[0x32]; } CameraMotionEntry;
/* Camera motion state: slot-2 motion id at +4 indexes motionEntries at +0x30. */
typedef struct { u8 pad[4]; s16 slot2MotionId; u8 pad2[0x2A]; CameraMotionEntry *motionEntries; } CameraMotionState;

/**
 * Resets effect channel 0 to effect 0. When input bit 0x100 is pressed,
 * switches the channel to effect 1, resets the mark count, plays indexed
 * sound 4, and starts camera slot-0 motion 0xC6 (or 0xFD when flag bit 2
 * of the current slot-2 motion entry is clear). The motion's object is
 * gCameraPos - 0x24, i.e. gCamera at 0x80075568.
 */
void start_camera_slot0_motion_on_input_bit_0x100(void) {
    init_effect_channel(0, 0);
    if (gInputPressed & 0x100) {
        init_effect_channel(0, 1);
        reset_mark_count();
        play_indexed_sound(gCameraPos, 4);
        if (((CameraMotionState *)gCameraMotion)->motionEntries[((CameraMotionState *)gCameraMotion)->slot2MotionId].flags & 4) {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xC6, 0xA, 0, 0);
        } else {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xFD, 0xA, 0, 0);
        }
    }
}
