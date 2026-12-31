extern s32 gInputHeld;
extern struct { char pad[0x44]; char *p; } gCameraMotion;
extern char gCamera;
void start_motion(void *, void *, int, int, int, int);
int get_state_value(int);
void update_effect_channel_charge(int);

/**
 * Channel-0 twin of trigger_camera_motion_d2: if input-held bit 0x100 is clear or state value 3 is
 * zero, stores the ROM float at 0x218828 into the float at camera-motion data +0x14C and starts camera
 * motion 0xDE (frame 0xA, slot 0) on the camera. Always charges effect channel 0 afterwards.
 */
void trigger_camera_motion_de(void) {
    if (!(gInputHeld & 0x100) || get_state_value(3) == 0) {
        *(f32 *)(gCameraMotion.p + 0x14C) = *(f32 *)0x218828;
        start_motion(&gCamera, &gCameraMotion, 0xDE, 0xA, 0, 0);
    }
    update_effect_channel_charge(0);
}

