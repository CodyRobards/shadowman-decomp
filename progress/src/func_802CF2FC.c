typedef struct { char pad[4]; void *f4; } Ent0;
void *play_sound_at();
void init_effect_channel();
s32 start_motion();
extern Ent0 D_80075500;
extern s32 gInputHeld;
extern char gCameraPos[];
extern char gCamera[];
extern char gCameraMotion[];
extern s16 D_00216C56;

void func_802CF2FC(void) {
    if (D_80075500.f4 == 0) {
        D_80075500.f4 = play_sound_at(gCameraPos, 0x7F, D_00216C56);
    }
    init_effect_channel(1, 1);
    if (!(gInputHeld & 0x200)) {
        start_motion(gCamera, gCameraMotion, 0x107, 0xA, 0x78, 1);
        init_effect_channel(1, 0);
    }
}

