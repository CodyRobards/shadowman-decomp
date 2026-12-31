extern u64 osGetTime(void);
extern void delay_for_seconds(f32);
extern u8 gBackgroundTaskPending;
extern u64 gFrameStartTime;

/**
 * Frame-rate throttle called twice per frame from the main loop: mode 1 stamps gFrameStartTime with
 * osGetTime(); mode 2 converts the elapsed ticks to seconds and, if still under the frame-time
 * threshold and throttling is enabled (gBackgroundTaskPending), blocks in delay_for_seconds() to hold the frame
 * rate.
 */
void throttle_frame_rate(u8 mode) {
    u64 elapsedTicks;

    switch (mode) {
    case 1:
        gFrameStartTime = osGetTime();
        break;
    case 2:
        elapsedTicks = osGetTime() - gFrameStartTime;
        if ((f32) elapsedTicks * *(f32 *) 0x200170 < *(f32 *) 0x200174 && gBackgroundTaskPending != 0) {
            delay_for_seconds(*(f32 *) 0x200178);
        }
        break;
    }
}

