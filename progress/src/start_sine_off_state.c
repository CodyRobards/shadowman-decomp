extern f32 math_sin(f32);
extern s32 send_message(void *, void *, s32);
extern u8 gSineOffMessage[];
extern u8 gSineToggleQueue[];

/* Sine on/off toggle state (stepped by update_sine_on_off_state):
 *   state      +0x2E byte: 1 while on, 0 while off
 *   timer      +0x30 s16 countdown in ticks until the next flip
 *   mode       +0x34 s32 behaviour mode
 *   numerator  +0x38 f32 first parameter below; step = scale / (numerator / min(onTime, offTime))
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

/* Parameters handed to start_sine_on_state/start_sine_off_state through
 * the call table: the same three floats stored into the state above. */
typedef struct {
    u8 pad00[0xC];
    f32 numerator;
    f32 onTime;
    f32 offTime;
} SineOnOffParams;

extern SineOnOffState gSineOnOffState;
extern u16 gCameraMotionMode;

/**
 * Start (or restart) the sine-timed on/off toggle in its off state,
 * unless camera motion mode bit 4 is set. Copies the numerator/onTime/
 * offTime parameters into gSineOnOffState and derives the tick step as
 * the float at 0x201E50 divided by (numerator / min(onTime, offTime));
 * state is cleared, the phase starts at that step, and the countdown
 * timer is loaded with offTime - sin(phase)*offTime. The off message is
 * then queued with blocking send. Called through a function pointer
 * table (no direct callers); start_sine_on_state is the matching on
 * variant and update_sine_on_off_state flips between the two.
 */
void start_sine_off_state(SineOnOffParams *params) {
    f32 numerator, onTime, offTime, minTime, step;

    if (!(gCameraMotionMode & 4)) {
        numerator = params->numerator;
        gSineOnOffState.numerator = numerator;
        onTime = params->onTime;
        gSineOnOffState.onTime = onTime;
        offTime = params->offTime;
        gSineOnOffState.offTime = offTime;
        minTime = offTime;
        if (!(onTime <= minTime)) minTime = onTime;
        minTime = numerator / minTime;
        gSineOnOffState.state = 0;
        step = *(f32 *)0x201E50 / minTime;
        gSineOnOffState.step = step;
        gSineOnOffState.phase = step;
        gSineOnOffState.timer = (s32)(gSineOnOffState.offTime - math_sin(step) * gSineOnOffState.offTime);
        send_message(gSineToggleQueue, gSineOffMessage, 1);
    }
}
