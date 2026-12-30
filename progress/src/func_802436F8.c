typedef struct B { char pad[0xC]; int f; } B;
typedef struct C { char pad[0x68]; B *p; } C;
typedef struct A { char pad[8]; int state; C *c; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);

int func_802436F8(A *a) {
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

