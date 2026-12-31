extern f32 math_sin(f32);
extern s32 send_message(void *, void *, s32);
extern u8 gSineOnMessage[];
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
 * Start (or restart) the sine-timed on/off toggle in its on state, unless
 * camera motion mode bit 4 is set. Copies the numerator/onTime/offTime
 * parameters into gSineOnOffState, sets state=1, and derives the tick
 * step as the float at 0x201E54 divided by (numerator / min(onTime,
 * offTime)); the starting phase is that step plus the float at
 * 0x201E58. The countdown timer is then loaded with sin(phase)*onTime
 * and the on message is queued with blocking send. Called through a
 * function pointer table (no direct callers); start_sine_off_state is
 * the matching off variant.
 */
void start_sine_on_state(SineOnOffParams *params) {
    f32 numerator, onTime, minTime, step;
    if (!(gCameraMotionMode & 4)) {
        numerator = params->numerator;
        gSineOnOffState.numerator = numerator;
        onTime = params->onTime;
        gSineOnOffState.onTime = onTime;
        gSineOnOffState.offTime = params->offTime;
        minTime = gSineOnOffState.offTime;
        if (!(onTime <= minTime)) minTime = onTime;
        step = *(f32 *)0x201E54 / (numerator / minTime);
        gSineOnOffState.state = 1;
        gSineOnOffState.step = step;
        gSineOnOffState.phase = step + *(f32 *)0x201E58;
        gSineOnOffState.timer = (s32)(math_sin(gSineOnOffState.phase) * gSineOnOffState.onTime);
        send_message(gSineToggleQueue, gSineOnMessage, 1);
    }
}
