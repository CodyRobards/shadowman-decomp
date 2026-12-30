typedef struct A { char pad[8]; int state; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern unsigned char D_8002D4A0;

int func_80243810(A *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a)) {
            a->state = 3;
            D_8002D4A0 = (D_8002D4A0 + 5) & 7;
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

