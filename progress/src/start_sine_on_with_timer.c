extern s32 send_message(void *, void *, s32);
extern u8 gSineOnMessage[];
extern u8 gSineToggleQueue[];

/* Sine on/off toggle state (stepped by update_sine_on_off_state):
 *   state      +0x2E byte: 1 while on, 0 while off
 *   timer      +0x30 s16 countdown in ticks until the next flip
 *   mode       +0x34 s32 behaviour mode
 *   numerator  +0x38 f32 first sine parameter
 *   onTime     +0x3C f32 on duration the timer is reloaded from
 *   offTime    +0x40 f32 off duration
 *   step       +0x44 f32 phase increment per tick
 *   phase      +0x48 f32 current sine phase */
typedef struct {
    u8 pad00[0x2E];
    u8 state;
    u8 pad2F;
    s16 timer;
    u8 pad32[2];
    s32 mode;
    f32 numerator;
    f32 onTime;
    f32 offTime;
    f32 step;
    f32 phase;
} SineOnOffState;

/* Parameters handed to start_sine_on_with_timer through the call table:
 * only the float at +0xC is read, as the initial on-state timer. */
typedef struct {
    u8 pad00[0xC];
    f32 initialTimer;
} SineOnParams;

extern SineOnOffState gSineOnOffState;
extern u16 gCameraMotionMode;

/**
 * Start the sine-timed on/off toggle in its on state with a fixed timer,
 * unless camera motion mode bit 4 is set. Unlike start_sine_on_state,
 * which derives the timer from sin(phase)*onTime, this sets state=1 and
 * loads the countdown timer directly with the parameter float at +0xC
 * (converted to ticks), then queues the on message with blocking send.
 * Called through a function pointer table (no direct callers), in the
 * same group as start_sine_on_state/start_sine_off_state and
 * update_sine_on_off_state, which flips the state when the timer expires.
 */
void start_sine_on_with_timer(SineOnParams *params) {
    if (!(gCameraMotionMode & 4)) {
        gSineOnOffState.state = 1;
        gSineOnOffState.timer = (s32)params->initialTimer;
        send_message(gSineToggleQueue, gSineOnMessage, 1);
    }
}
