typedef struct {
    u8 pad0[0x2E];
    u8 state;
    u8 pad2F;
    s16 timer;
    u8 pad32[2];
    s32 mode;
    u8 pad38[4];
    f32 onTime;
    f32 offTime;
    f32 step;
    f32 phase;
} S59738;
extern S59738 D_80059738;
extern u8 D_8005901C[];
extern u8 D_8002D1B4[];
extern u8 D_8002D1C0[];
f32 math_sin(f32);
s32 sendMessage();

/**
 * Steps a sine-timed on/off toggle (called via a table each frame): when its countdown timer expires
 * it flips state, reloads the timer from sin(phase) scaled by onTime (offTime scaled by 1-sin(phase)
 * when turning off), advances phase by step, and sends the corresponding on/off message. In mode 2 the
 * phase ping-pongs at the upper limit, flipping state immediately on reversal. Returns 1 when phase is
 * at or past either end of its range, else 0.
 */
s32 update_sine_on_off_state(void) {
    S59738 *s = &D_80059738;

    if (s->state) {
        if (s->timer-- <= 0) {
            s->state = 0;
            s->timer = s->offTime - math_sin(s->phase) * s->offTime;
            sendMessage(D_8005901C, D_8002D1C0, 1);
            s->phase += s->step;
        }
    } else {
        if (s->timer-- <= 0) {
            s->state = 1;
            s->timer = math_sin(s->phase) * s->onTime;
            sendMessage(D_8005901C, D_8002D1B4, 1);
            s->phase += s->step;
        }
    }
    s = &D_80059738;
    if (s->phase >= *(f32 *)0x201E5C && s->mode == 2) {
        s->phase = *(f32 *)0x201E5C - s->step;
        s->step = -s->step;
        if (!s->state) {
            s->state = 1;
            sendMessage(D_8005901C, D_8002D1B4, 1);
            s->timer = math_sin(s->phase) * s->onTime;
        } else {
            s->state = 0;
            sendMessage(D_8005901C, D_8002D1C0, 1);
            s->timer = s->offTime - math_sin(s->phase) * s->offTime;
        }
    }
    if (D_80059738.phase >= *(f32 *)0x201E60 || D_80059738.phase <= 0.0f) {
        return 1;
    }
    return 0;
}
