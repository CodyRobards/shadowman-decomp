extern u8 D_8007DB7E;
extern s32 D_800458F0;
extern u8 screen_fade_active(void);
extern void func_80269CE4(void);
extern void update_first_level_gauge(void *);
extern void func_8026A38C(void *);
extern void func_8026A420(void *);
extern void func_8026A4B4(void *);
extern void update_fifth_level_gauge_timer(void *);
extern void tick_gauge_colour_fade(void);

s32 update_level_gauges(void *arg0) {
    if (D_8007DB7E == 0 && D_800458F0 == 0 && screen_fade_active() == 0) {
        func_80269CE4();
        update_first_level_gauge(arg0);
        func_8026A38C(arg0);
        func_8026A420(arg0);
        func_8026A4B4(arg0);
        update_fifth_level_gauge_timer(arg0);
        tick_gauge_colour_fade();
        return 1;
    }
    return 0;
}

