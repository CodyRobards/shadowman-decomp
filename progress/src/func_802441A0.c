typedef struct { int pad0[4]; void *unk10; } Sub;
typedef struct { int pad0[2]; unsigned int state; Sub *sub; } Obj;
extern int tick_countdown_timer(Obj *);
extern void complete_state_transition(Obj *);
extern void free_effect_emitter_if_expired(void *);
int func_802441A0(Obj *arg0) {
    Sub *s;
    switch (arg0->state) {
    case 1:
        if (tick_countdown_timer(arg0) != 0) {
            s = arg0->sub;
            if (s->unk10 != 0) {
                free_effect_emitter_if_expired(s->unk10);
                s->unk10 = 0;
            }
            arg0->state = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(arg0);
        break;
    }
    return 1;
}
