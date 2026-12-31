void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
typedef struct {
    u8 pad[0x44];
    u8 *motionData;
} CameraMotionState;
extern CameraMotionState gCameraMotion;

/**
 * Camera-motion trigger for effect channel 0 (one of a table-dispatched
 * series in this cluster; cf. trigger_effect_channel_1_motion). While
 * input bit 0x100 is pressed it starts camera motion 0xF2 in slot 0
 * (from frame 10) and arms the slot's float parameter in the motion data
 * with a ROM constant; otherwise it resets effect channel 0 to effect 0.
 * Called through a pointer table, not directly.
 */
void trigger_effect_channel_0_motion_f2(void) {
    if (gInputPressed & 0x100) {
        start_motion(gCamera, &gCameraMotion, 0xF2, 0xA, 0x14, 0);
        *(f32 *)(gCameraMotion.motionData + 0x14C) = *(f32 *)0x218838;
    } else {
        init_effect_channel(0, 0);
    }
}
