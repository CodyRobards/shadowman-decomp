typedef struct {
    char pad0[0x2A];
    s16 unk2A;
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

void update_fire_channel_from_input(void) {
    if (gPrevInputHeld & 0x100) {
        if (!(gInputHeld & 0x100)) {
            if ((s32)((*(f32 *)0x21880C - get_state_value(3) * *(f32 *)0x218808) + *(f32 *)0x218810) < gCameraMotion.unk2A) {
                start_motion(gCamera, &gCameraMotion, 0xDA, 0xA, 0, 0);
                fire_effect_channel_0();
            } else {
                call_effect_channel_handler(4, -0x2710);
            }
        }
    }
    if (gInputHeld & 0x100) {
        update_effect_channel_charge(0);
        if (get_state_value(4) >= 0x3E9) {
            start_motion(gCamera, &gCameraMotion, 0xDD, 0xA, 0x50, 0);
        }
    } else {
        if (D_8007DBC0 != 2) {
            init_effect_channel(0, 0);
        }
    }
    if (gCameraMotion.unk2A > D_800458CC && !(gInputHeld & 0x100)) {
        start_motion(gCamera, &gCameraMotion, 0xD4, 0xA, 0x96, 0);
    }
}

