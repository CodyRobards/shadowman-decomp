void set_level_gauge_flag(int a, int b);
extern s32 gLevelGaugePart2NearCount;
extern s32 gLevelGaugePart1NearCount;
extern u8 gLevelGaugePart1DefaultOn;

void update_level_gauge_flags(void) {
    if (gLevelGaugePart1NearCount > 0) {
        set_level_gauge_flag(1, 0);
    } else {
        set_level_gauge_flag(1, gLevelGaugePart1DefaultOn);
    }
    if (gLevelGaugePart2NearCount > 0) {
        set_level_gauge_flag(2, 0);
    } else {
        set_level_gauge_flag(2, 1);
    }
    gLevelGaugePart1NearCount = 0;
    gLevelGaugePart2NearCount = 0;
}

