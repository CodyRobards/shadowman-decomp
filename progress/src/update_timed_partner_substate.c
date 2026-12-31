typedef struct { char pad[0xC]; s32 subState; char pad2[6]; char flag16; } TimedSubStateObject;
typedef struct { char pad[0x68]; TimedSubStateObject *subState; } TimedStatePartner68;
typedef struct { char pad[8]; s32 state; TimedStatePartner68 *partner; } TimedStateWithPartner68;
s32 tick_countdown_timer(void *);
void complete_state_transition(void *);

/**
 * One step of a timed state machine (called through a function table, no
 * direct callers). In state 1 it waits for tick_countdown_timer to expire;
 * on expiry it sets the partner sub-object's subState (+0xC, reached via
 * partner at +0xC then subState at +0x68) to 3, clears its flag byte at
 * +0x16, and enters state 3. State 3 calls complete_state_transition;
 * states 0 and 2 do nothing. Always returns 1.
 */
s32 update_timed_partner_substate(TimedStateWithPartner68 *entry) {
    TimedSubStateObject *subState;
    switch ((u32)entry->state) {
    case 1:
        if (tick_countdown_timer(entry)) {
            subState = entry->partner->subState;
            if (subState != 0) { subState->subState = 3; subState->flag16 = 0; }
            entry->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(entry);
        break;
    }
    return 1;
}
