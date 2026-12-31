typedef struct {
    s32 pad0;
    s32 flags;
    s32 state;
} TimedTransitionState;
s32 tick_countdown_timer(TimedTransitionState *);
void complete_state_transition(TimedTransitionState *);

/**
 * One step of a table-dispatched timed state machine (cf.
 * update_timed_camera_state and update_delayed_spawn_sequence in this
 * cluster), always returning 1 so the dispatcher keeps stepping it.
 * States 0 and 2 are idle; state 1 waits for tick_countdown_timer to
 * expire and then advances to state 3; state 3 runs the shared
 * complete_state_transition helper, which finishes the transition
 * (state 4, or back to 0 when flag bit 1 requests a restart).
 */
s32 update_timed_transition_state(TimedTransitionState *step) {
    switch ((u32)step->state) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(step) != 0) {
            step->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(step);
        break;
    }
    return 1;
}
