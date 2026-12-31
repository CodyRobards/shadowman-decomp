void set_level_gauge_flag(int a, int b);
extern s32 D_80075AA4;
extern s32 D_80075B3C;
extern u8 gLevelGaugePart1DefaultOn;

void update_level_gauge_flags(void) {
    if (D_80075B3C > 0) {
        set_level_gauge_flag(1, 0);
    } else {
        set_level_gauge_flag(1, gLevelGaugePart1DefaultOn);
    }
    if (D_80075AA4 > 0) {
        set_level_gauge_flag(2, 0);
    } else {
        set_level_gauge_flag(2, 1);
    }
    D_80075B3C = 0;
    D_80075AA4 = 0;
}

