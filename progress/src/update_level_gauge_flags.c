void set_level_gauge_flag(int a, int b);
extern s32 gLevelGaugePart2NearCount;
extern s32 gLevelGaugePart1NearCount;
extern u8 gLevelGaugePart1DefaultOn;

/**
 * Refreshes the first two level-gauge display flags from the per-frame near counters: if the part-1
 * counter is positive flag 1 is cleared, otherwise it follows gLevelGaugePart1DefaultOn; flag 2 is
 * cleared if the part-2 counter is positive and set otherwise. Both counters are then reset to zero.
 */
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

