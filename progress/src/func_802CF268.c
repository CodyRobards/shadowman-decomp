s32 play_sound_at(s32 *, s32, s16);
s32 start_motion(void *, void *, s32, s32, s32, s32);
s32 init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gCameraPos;
extern s16 D_216C56;

void func_802CF268(void) {
    s32 *__base_D_80075500;
    __base_D_80075500 = &D_80075500;
    if ((*__base_D_80075500) == 0) {
        (*__base_D_80075500) = play_sound_at(&gCameraPos, 0x7F, D_216C56);
    }
    init_effect_channel(0, 1);
    if (!(gInputHeld & 0x100)) {
        start_motion(&gCamera, &gCameraMotion, 0x106, 0xA, 0x78, 0);
        init_effect_channel(0, 0);
    }
}

