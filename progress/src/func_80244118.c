typedef struct A { char pad[8]; int state; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern void func_80243050(void);
extern int gGlobalStage;

int func_80244118(A *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a)) {
            gGlobalStage = gGlobalStage + 1;
            func_80243050();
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

