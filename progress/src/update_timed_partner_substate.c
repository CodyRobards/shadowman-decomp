typedef struct { char pad[0xC]; s32 v; char pad2[6]; char c; } B;
typedef struct { char pad[0x68]; B *b; } A;
typedef struct { char pad[8]; s32 state; A *p; } T;
s32 tick_countdown_timer(void *);
void complete_state_transition(void *);

s32 update_timed_partner_substate(T *arg0) {
    B *b;
    switch ((u32)arg0->state) {
    case 1:
        if (tick_countdown_timer(arg0)) {
            b = arg0->p->b;
            if (b != 0) { b->v = 3; b->c = 0; }
            arg0->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(arg0);
        break;
    }
    return 1;
}

