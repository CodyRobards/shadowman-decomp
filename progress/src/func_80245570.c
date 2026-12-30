typedef struct { int pad0[2]; int state; struct { char pad[0x6C]; struct { char p[0x38]; unsigned char b; char q[11]; unsigned flags; } *e; } *c; } S;
int tick_countdown_timer(S *);
void complete_state_transition(S *);
void start_level_entry(int);
int func_80245570(S *a) {
    switch ((unsigned)a->state) {
    case 1:
        if (tick_countdown_timer(a) != 0) {
            if (a->c->e->flags & 0x10010000) {
                if (a->c->e->b == 0) {
                    start_level_entry(8);
                }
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

