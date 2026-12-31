extern u32 D_8002D170; extern s32 D_800458F0; extern s32 gMusicState; extern u32 gSwayClock;
/**
 * Returns nonzero when sound/effect triggers are suppressed (callers test == 0 to allow a
 * sound/effect). If the shared flag word D_800458F0 is nonzero, suppression lasts while the u32
 * deadline at D_8002D170 is >= the sway clock gSwayClock; otherwise suppression is active when music
 * is playing (gMusicState != 0) and the s16 at gMusicState+0x14 is 0. The exact subsystem meanings of
 * D_800458F0/D_8002D170 are not pinned down, so those names are kept.
 */
s32 sound_effect_suppression_active(void) {
    if (D_800458F0 != 0) return (u32)D_8002D170 >= (u32)gSwayClock;
    if (gMusicState != 0) {
        if (*(s16 *)((u8 *)&gMusicState + 0x14) == 0) return 1;
    }
    return 0;
}
