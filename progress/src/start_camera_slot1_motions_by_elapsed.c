typedef struct { u8 pad00[0x2A]; s16 elapsed[3]; } CameraMotionElapsedState;
extern CameraMotionElapsedState gCameraMotion;
extern char gCamera[];
extern s32 gInputPressed;
void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);

/**
 * Resets effect channel 1 to effect 0. Slot-1 counterpart of the slot-0
 * function at 0x802CDAD0: once slot 1's elapsed counter (advanced per tick
 * by update_node_motions, cleared by start_motion) reaches 0x1C, a newly
 * pressed input bit 0x200 starts camera slot-1 motion 0xCF at frame 0xA
 * with argument 0x14; once it reaches 0x65, slot-1 motion 0xC8 starts at
 * frame 0xA with argument 0x78.
 */
void start_camera_slot1_motions_by_elapsed(void) {
    init_effect_channel(1, 0);
    if (gCameraMotion.elapsed[1] >= 0x1C) {
        if (gInputPressed & 0x200) {
            start_motion(gCamera, &gCameraMotion, 0xCF, 0xA, 0x14, 1);
        }
    }
    if (gCameraMotion.elapsed[1] >= 0x65) {
        start_motion(gCamera, &gCameraMotion, 0xC8, 0xA, 0x78, 1);
    }
}
