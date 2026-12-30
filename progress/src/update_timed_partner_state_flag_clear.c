typedef struct TimedPartnerStateA {
    u8 pad0[8];
    s32 state;
    struct TimedPartnerStateB *partner;
    u8 pad10[8];
    s32 limit;
    s32 step;
    u8 pad20[0x18];
    s32 accumulator;
} TimedPartnerStateA;
typedef struct TimedPartnerStateB {
    u8 pad[0x1C];
    f32 travelled;
    u8 pad2[0x7A-0x20];
    s16 flag;
} TimedPartnerStateB;
extern s32 tick_countdown_timer(TimedPartnerStateA *a);
extern void complete_state_transition(TimedPartnerStateA *a);
/**
 * One step of a timed partner state machine (the flag-clear variant of
 * update_timed_partner_state, called through a function table): state 1
 * waits for tick_countdown_timer to expire while the partner's flag at
 * +0x7A is 0 (dropping back to state 0 if it is set), zeroes the
 * accumulator and enters state 2; state 2 adds |step| to the accumulator,
 * moves the partner's float at +0x1C by the signed step, and enters
 * state 3 once the accumulator reaches the limit; state 3 calls
 * complete_state_transition and sets the partner flag. States 0 and 4 do
 * nothing. Always returns 1.
 */
s32 update_timed_partner_state_flag_clear(TimedPartnerStateA *stateObj) {
    TimedPartnerStateB *partner = stateObj->partner;
    switch (stateObj->state) {
    case 1:
        if (partner->flag == 0) {
            if (tick_countdown_timer(stateObj)) {
                stateObj->accumulator = 0;
                stateObj->state = 2;
            }
        } else {
            stateObj->state = 0;
        }
        break;
    case 0:
        break;
    case 2: {
        s32 step = stateObj->step;
        s32 accumulated = stateObj->accumulator;
        if (step < 0) step = -step;
        accumulated += step;
        stateObj->accumulator = accumulated;
        partner->travelled += (f32)stateObj->step;
        if (stateObj->accumulator >= stateObj->limit) stateObj->state = 3;
        break;
    }
    case 3:
        complete_state_transition(stateObj);
        partner->flag = 1;
        break;
    case 4:
        break;
    }
    return 1;
}
