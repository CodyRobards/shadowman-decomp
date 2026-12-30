typedef struct { s32 pad0; s32 pad4; s32 state; } S;
s32 tick_countdown_timer(S*);
void complete_state_transition(S*);

s32 func_80243A94(S *a) {
    switch ((u32)a->state) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(a) != 0) {
            a->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(a);
        break;
    }
    return 1;
}

