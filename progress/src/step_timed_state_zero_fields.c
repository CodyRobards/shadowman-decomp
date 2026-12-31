typedef struct TimedInner { s32 word_00; char pad_04[0x24]; s32 word_28; s32 word_2C; s32 word_30; } TimedInner;
typedef struct TimedSub { char pad_00[0x6C]; TimedInner *inner; } TimedSub;
typedef struct TimedObj { char pad_00[8]; s32 state; TimedSub *sub; } TimedObj;
extern s32 tick_countdown_timer(TimedObj *);
extern void complete_state_transition(TimedObj *);

/* State values for TimedObj.state. */
#define TIMED_STATE_COUNTDOWN 1
#define TIMED_STATE_COMPLETE  3

/**
 * Advances a timed state object by one step and always returns 1.
 * In state 1 it ticks the countdown timer; when the timer expires it
 * zeroes the four words of the object's inner block and moves to
 * state 3. In state 3 it completes the state transition. States 0
 * and 2 do nothing.
 */
s32 step_timed_state_zero_fields(TimedObj *obj) {
    switch ((u32) obj->state) {
    case 0:
        break;
    case TIMED_STATE_COUNTDOWN:
        if (tick_countdown_timer(obj) != 0) {
            TimedInner *inner = obj->sub->inner;
            inner->word_00 = 0;
            inner->word_28 = 0;
            inner->word_2C = 0;
            inner->word_30 = 0;
            obj->state = TIMED_STATE_COMPLETE;
        }
        break;
    case 2:
        break;
    case TIMED_STATE_COMPLETE:
        complete_state_transition(obj);
        break;
    }
    return 1;
}
