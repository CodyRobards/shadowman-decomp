typedef struct B { char pad[0x6C]; int *p; } B;
typedef struct A { char pad[8]; int state; B *b; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);

int func_80244DF4(A *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a)) {
            *a->b->p = 2;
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

