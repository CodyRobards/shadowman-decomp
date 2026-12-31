typedef struct {
    void *next, *prev;
    u64 interval, value;
    void *queue, *message;
} Timer227;
extern u64 convert_f32_to_u64(f32);
extern s32 osSetTimer(Timer227 *, u64, u64, void *, void *);
extern s32 receive_message(void *, void *, s32);
extern s32 gTimerDelayQueue;

/**
 * Blocks for approximately the given number of seconds: converts seconds times the tick-rate constant
 * at 0x20017C to timer ticks, arms a one-shot timer that posts to the queue at gTimerDelayQueue, then waits
 * (blocking) to receive that timer message. Called by throttle_frame_rate to cap the frame rate.
 */
void delay_for_seconds(f32 seconds)
{
    Timer227 timer;
    u64 ticks = convert_f32_to_u64(seconds * *(f32 *)0x20017C);
    osSetTimer(&timer, ticks, 0, &gTimerDelayQueue, 0);
    receive_message(&gTimerDelayQueue, 0, 1);
}
