extern s32 D_8002D4B0;
s32 tick_countdown_timer(TimedState44924 *);
void complete_state_transition(TimedState44924 *);

/**
 * One step of a table-driven delayed state transition (called through a
 * table, no direct callers): states 0 and 2 do nothing; state 1 ticks the
 * countdown and, when it expires, sets the linked partner's flag at +0x7A
 * to 1, advances to state 3, and copies this object's word at +0x18 into
 * the global mode word D_8002D4B0 (read as a 1..4 selection by the
 * actor-pair and camera-transition code); state 3 completes the transition.
 * Always returns 1.
 */
s32 update_delayed_global_trigger_state(TimedState44924 *obj) {
    u32 state = obj->state;
    switch (state) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(obj) != 0) {
            obj->partner->flag = state;
            obj->state = 3;
            D_8002D4B0 = obj->limit;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(obj);
        break;
    }
    return 1;
}
