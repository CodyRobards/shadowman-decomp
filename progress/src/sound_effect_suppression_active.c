extern u32 D_8002D170; extern s32 D_800458F0; extern s32 gMusicState; extern u32 gSwayClock;
s32 sound_effect_suppression_active(void) {
    if (D_800458F0 != 0) return (u32)D_8002D170 >= (u32)gSwayClock;
    if (gMusicState != 0) {
        if (*(s16 *)((u8 *)&gMusicState + 0x14) == 0) return 1;
    }
    return 0;
}
