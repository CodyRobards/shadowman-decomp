extern u8 D_8007DB7E;
extern s32 D_800458F0;
extern u8 screen_fade_active(void);
extern void update_level_gauge_flags(void);
extern void update_first_level_gauge(void *);
extern void update_second_level_gauge(void *);
extern void update_third_level_gauge(void *);
extern void update_fourth_level_gauge(void *);
extern void update_fifth_level_gauge_timer(void *);
extern void tick_gauge_colour_fade(void);

/**
 * Updates the five level-gauge HUD elements for the current level: when the display flag byte
 * D_8007DB7E, the shared flag word D_800458F0 and any screen fade are all inactive, it refreshes the
 * gauge flags, ticks gauges one through five and fades their colours, returning 1; otherwise it does
 * nothing and returns 0.
 */
s32 update_level_gauges(void *gaugeContext) {
    if (D_8007DB7E == 0 && D_800458F0 == 0 && screen_fade_active() == 0) {
        update_level_gauge_flags();
        update_first_level_gauge(gaugeContext);
        update_second_level_gauge(gaugeContext);
        update_third_level_gauge(gaugeContext);
        update_fourth_level_gauge(gaugeContext);
        update_fifth_level_gauge_timer(gaugeContext);
        tick_gauge_colour_fade();
        return 1;
    }
    return 0;
}

