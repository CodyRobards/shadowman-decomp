s32 playSound();
f32 distance_sq_between_points();
s32 retire_actor();
s32 count_menu_entries();
s32 call_effect_channel_handler();
extern u16 gCameraMotionMode;
extern char gCameraPos[];

void retire_object_when_near_camera(void *arg0) {
    char *p = *(char **)((char *)arg0 + 8);

    if (!(gCameraMotionMode & 4) && (*(s16 *)((char *)arg0 + 0x16) != 0x10) && (distance_sq_between_points(gCameraPos, p + 0x24) < *(f32 *)0x20B404)) {
        playSound(0xD0, gCameraPos, 0);
        retire_actor(arg0);
        call_effect_channel_handler(7, count_menu_entries(2) >= 2 ? 0x28 : 0x14);
    }
}

