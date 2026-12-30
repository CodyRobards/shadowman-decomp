typedef struct {
    char pad0[0x2A];
    s16 motionState2A;
} S80075518;

extern s32 gInputHeld, D_800458CC;
extern u16 gPrevInputHeld;
extern S80075518 gCameraMotion;
extern char gCamera[];
extern u8 D_8007DBC0;
void start_motion();
void fire_effect_channel_0(void);
s32 get_state_value(s32);
void call_effect_channel_handler(s32, s32);
void init_effect_channel(s32, s32);
void update_effect_channel_charge(s32);

#define FIRE_BUTTON 0x100
#define MOTION_FIRE_RELEASE 0xDA
#define MOTION_FIRE_FULL_CHARGE 0xDD
#define MOTION_FIRE_IDLE 0xD4

/**
 * Handles the fire button (input bit 0x100) for effect channel 0 each frame:
 * on release it fires the channel (or cancels the charge handler, depending
 * on the gauge-derived threshold), while held it charges the channel and
 * plays the full-charge camera motion once the gauge reaches 1000. When the
 * button is idle it reinitialises the channel and can play the idle motion.
 */
void update_fire_channel_from_input(void) {
    if (gPrevInputHeld & FIRE_BUTTON) {
        if (!(gInputHeld & FIRE_BUTTON)) {
            if ((s32)((*(f32 *)0x21880C - get_state_value(3) * *(f32 *)0x218808) + *(f32 *)0x218810) < gCameraMotion.motionState2A) {
                start_motion(gCamera, &gCameraMotion, MOTION_FIRE_RELEASE, 0xA, 0, 0);
                fire_effect_channel_0();
            } else {
                call_effect_channel_handler(4, -0x2710);
            }
        }
    }
    if (gInputHeld & FIRE_BUTTON) {
        update_effect_channel_charge(0);
        if (get_state_value(4) >= 0x3E9) {
            start_motion(gCamera, &gCameraMotion, MOTION_FIRE_FULL_CHARGE, 0xA, 0x50, 0);
        }
    } else {
        if (D_8007DBC0 != 2) {
            init_effect_channel(0, 0);
        }
    }
    if (gCameraMotion.motionState2A > D_800458CC && !(gInputHeld & FIRE_BUTTON)) {
        start_motion(gCamera, &gCameraMotion, MOTION_FIRE_IDLE, 0xA, 0x96, 0);
    }
}
