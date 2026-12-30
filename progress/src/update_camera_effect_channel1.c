typedef struct {
    u8 pad[0x2C];
    s16 unk2C;
} S80075518;

s32 get_state_value(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void spawn_effect_channel1(void);
void call_effect_channel_handler(s32, s32);
void update_effect_channel_charge(s32);
void init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern u16 gPrevInputHeld;
extern s32 D_800458CC;
extern S80075518 gCameraMotion;
extern u8 gCamera[];
extern u8 gEffectChannel1Index;

void update_camera_effect_channel1(void) {
    if ((gPrevInputHeld & 0x200) && !(gInputHeld & 0x200)) {
        if ((s32) ((*(f32 *)0x218818 - ((f32) get_state_value(3) * *(f32 *)0x218814)) + *(f32 *)0x21881C) < gCameraMotion.unk2C) {
            start_motion(gCamera, &gCameraMotion, 0xCE, 0xA, 0, 1);
            spawn_effect_channel1();
        } else {
            call_effect_channel_handler(4, -10000);
        }
    }
    if (gInputHeld & 0x200) {
        update_effect_channel_charge(1);
        if (get_state_value(4) > 1000) {
            start_motion(gCamera, &gCameraMotion, 0xD1, 0xA, 0x50, 1);
        }
    } else {
        if (gEffectChannel1Index != 2) {
            init_effect_channel(1, 0);
        }
    }
    if (gCameraMotion.unk2C > D_800458CC && !(gInputHeld & 0x200)) {
        start_motion(gCamera, &gCameraMotion, 0xC8, 0xA, 0x96, 1);
    }
}

