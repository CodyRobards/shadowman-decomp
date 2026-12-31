typedef struct A { char pad[8]; int state; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern void apply_global_stage_flags(void);
extern int gGlobalStage;

/**
 * Timed-state step handler, called through a table. In state 1 it waits for tick_countdown_timer to
 * expire, then increments gGlobalStage, applies that stage's flags via apply_global_stage_flags, and
 * moves to state 3; state 3 calls complete_state_transition. States 0 and 2 do nothing. Always returns
 * 1.
 */
int step_timed_state_advance_global_stage(A *stateObj) {
    switch ((unsigned)stateObj->state) {
    case 1:
        if (tick_countdown_timer(stateObj)) {
            gGlobalStage = gGlobalStage + 1;
            apply_global_stage_flags();
            stateObj->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(stateObj);
        break;
    }
    return 1;
}

