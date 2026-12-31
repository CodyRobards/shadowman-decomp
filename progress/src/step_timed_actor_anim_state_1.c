typedef struct { char pad[0xC]; s32 v; } B;
typedef struct { char pad[8]; s32 state; } A;
typedef struct { char pad[8]; s32 state; A *p; } T;
s32 tick_countdown_timer(void *);
void complete_state_transition(void *);

/**
 * One tick of a table-dispatched timed actor state machine (always returns 1). State 1 waits for
 * tick_countdown_timer to expire, then sets the actor object's animation state (the word at +0xC of
 * the object at actor+0x68) to 1 and moves to state 3; state 3 calls complete_state_transition; states
 * 0 and 2 do nothing.
 */
s32 step_timed_actor_anim_state_1(T *step) {
    B *animState;
    switch ((u32)step->state) {
    case 1:
        if (tick_countdown_timer(step)) {
            animState = *(B **)((char *)step->p + 0x68);
            if (animState != 0) animState->v = 1;
            step->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(step);
        break;
    }
    return 1;
}

