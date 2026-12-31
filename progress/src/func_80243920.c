extern unsigned char gTimedStateGlobalCounter;
extern int tick_countdown_timer(void *);
extern void complete_state_transition(void *);
int func_80243920(unsigned *arg0) {
    switch (arg0[2]) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(arg0) != 0) {
            gTimedStateGlobalCounter = 7;
            arg0[2] = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(arg0);
        break;
    }
    return 1;
}

