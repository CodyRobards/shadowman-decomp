/* Limit holder reached through the value holder: limit at +0x20. */
typedef struct B2 { int pad[8]; int f20; } B2;
/* Object holding the current value at +8 and its limit holder at +0x10. */
typedef struct P { int pad0[2]; int f8; int pad1; B2 *f10; } P;
/* Object cleared when the pending value is applied. */
typedef struct Q { int f0; int pad[9]; int f28; int f2C; int f30; } Q;
/* Node pointed to by the behaviour state, with the value holder at
 * +0x68 and the object to clear at +0x6C. */
typedef struct O { char pad[0x68]; P *f68; Q *f6C; } O;
/* Timed behaviour state: state at +8, node at +0xC, pending value at
 * +0x18; the countdown timer tick_countdown_timer drives sits at
 * +0x30/+0x34 (reload/remaining). */
typedef struct A { int pad0[2]; int state; O *obj; int pad1[2]; int val; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);

/**
 * One step of a timed behaviour: in state 1 it waits for the countdown
 * timer to fire, then applies the pending value to the linked holder
 * (only if it is below the holder's limit and different from the current
 * value, clearing the linked object's fields and storing the new value)
 * and moves to state 3, which completes the transition. States 0 and 2
 * do nothing. Always returns 1.
 */
int step_timed_pending_value(A *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a) != 0) {
            O *o = a->obj;
            P *p = o->f68;
            if (p != 0 && a->val < p->f10->f20 && a->val != p->f8) {
                Q *q = o->f6C;
                q->f0 = 0;
                q->f28 = 0;
                q->f2C = 0;
                q->f30 = 0;
                p->f8 = a->val;
            }
            a->state = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(a);
        break;
    }
    return 1;
}
