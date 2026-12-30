extern s32 gInputHeld;
extern struct { char pad[0x44]; char *p; } gCameraMotion;
extern char gCamera;
void start_motion(void *, void *, int, int, int, int);
int get_state_value(int);
void update_effect_channel_charge(int);

void func_802CDEE0(void) {
    if (!(gInputHeld & 0x100) || get_state_value(3) == 0) {
        *(f32 *)(gCameraMotion.p + 0x14C) = *(f32 *)0x218828;
        start_motion(&gCamera, &gCameraMotion, 0xDE, 0xA, 0, 0);
    }
    update_effect_channel_charge(0);
}

