extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gCameraMotion;
extern s32 gCamera[];
extern s32 gActorSlots;
extern f32 D_8003AD88;
s32 start_motion(void *object, void *motionState, s32 newMotionId, s32 startFrame, s32 arg4, s32 slot);
void update_underwater_camera_motions(void);
void update_water_impulse(void);
s32 camera_under_water(void);

typedef struct { s32 pointerValue; } Field_s32;
/**
 * Per-frame camera driver. Updates underwater and water-impulse camera
 * motions, clears gCamera[6], then starts a camera motion chosen by the
 * held/pressed input buttons and by whether the camera is underwater.
 * Finally it sets the float D_8003AD88 from the two s32 flags at offsets
 * 8 and 0x18 in gActorSlots: both set, exactly one set, or neither each
 * select a different constant.
 */
void update_camera_motion_from_input(void) {
    update_underwater_camera_motions();
    gCamera[6] = 0;
    update_water_impulse();
    if (gInputHeld & 1) {
        start_motion(gCamera, &gCameraMotion, 0x24, 0xA, 0x8C, 2);
        return;
    }
    if (gInputPressed & 0x80) {
        start_motion(gCamera, &gCameraMotion, 0x28, 0xA, 0x1E, 2);
        *(s32 *)((((Field_s32 *) ((char *)&gCameraMotion + 0x44))->pointerValue) + 0x14C) = 0;
        *(s32 *)((((Field_s32 *) ((char *)&gCameraMotion + 0x44))->pointerValue) + 0x20C) = 0;
    }
    if (camera_under_water() == 0) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    }
    if ((gInputHeld & 0x28) != 0x28) {
        if (!(gInputHeld & 0x01000000)) {
            start_motion(gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
        }
    }
    {
        char *actorSlots = (char *)&gActorSlots;
        f32 selectedValue;
        if (*(s32 *)(actorSlots + 8) != 0) {
            if (*(s32 *)(actorSlots + 0x18) != 0) {
                D_8003AD88 = *(f32 *)0x2187E4;
                return;
            }
            selectedValue = *(f32 *)0x2187E8;
        } else {
            if (*(s32 *)(actorSlots + 0x18) != 0) {
                selectedValue = *(f32 *)0x2187E8;
            } else {
                selectedValue = *(f32 *)0x2187EC;
            }
        }
        D_8003AD88 = selectedValue;
    }
}
