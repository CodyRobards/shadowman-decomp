typedef struct B { char pad[0xC]; int f; } B;
typedef struct C { char pad[0x68]; B *p; } C;
typedef struct A { char pad[8]; int state; C *c; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);

/**
 * One tick of a table-dispatched timed state machine (always returns 1). State 1 waits for
 * tick_countdown_timer to expire, then clears the actor object's animation state word (at +0xC of the
 * object at partner+0x68) to 0 and moves to state 3; state 3 calls complete_state_transition; states 0
 * and 2 do nothing. Counterpart of step_timed_actor_anim_state_1, which sets that word to 1.
 */
int step_timed_actor_anim_state_0(A *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a)) {
            B *p = a->c->p;
            if (p != 0) {
                p->f = 0;
            }
            a->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(a);
        break;
    }
    return 1;
}

