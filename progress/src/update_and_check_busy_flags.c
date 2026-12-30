extern s32 screen_fade_active(void);
extern s32 poll_wave_marker_passed(void);
extern s32 poll_wave_marker_fraction_passed(void);
extern void clear_busy_flag4_when_ready(void);
extern void tick_busy_flag2_timer(void);
extern s32 gScriptBusyFlags[];

/**
 * Ticks the script transition timers (busy flags 2 and 4) and clears flags 5-7 when their screen-fade
 * / wave-marker conditions pass. Returns 1 only when every busy flag (0-8) is clear, telling
 * tick_script_commands the queue may advance, and clears flag 3 for the next frame.
 */
s32 update_and_check_busy_flags(void) {
    s32 *busyFlags;
    s32 allIdle;

    busyFlags = gScriptBusyFlags;
    tick_busy_flag2_timer();
    clear_busy_flag4_when_ready();
    if (busyFlags[5] == 1 && !(screen_fade_active() & 0xFF)) {
        busyFlags[5] = 0;
    }
    if (busyFlags[6] == 1 && poll_wave_marker_passed() != 0) {
        busyFlags[6] = 0;
    }
    if (busyFlags[7] == 1 && poll_wave_marker_fraction_passed() != 0) {
        busyFlags[7] = 0;
    }
    allIdle = 0;
    if (busyFlags[0] == 0 && busyFlags[1] == 0 && busyFlags[2] == 0 && busyFlags[3] == 0 && busyFlags[5] == 0 && busyFlags[6] == 0 && busyFlags[7] == 0 && busyFlags[8] == 0) {
        allIdle = busyFlags[4] == 0;
    }
    busyFlags[3] = 0;
    return allIdle;
}
