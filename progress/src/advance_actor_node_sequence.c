typedef struct { s32 pad0[3]; s16 *start; s16 *cur; s16 pad14[2]; s16 x18; s16 pad1a[4]; s16 x22; s32 pad24[8]; u32 flags; } P;
extern P *gActor;
extern u16 gCameraGoalNode;
void reset_actor_attack_state(void);
void set_actor_state(int);
void advance_actor_node_sequence(void) {
    P *p = gActor;
    s16 *c;
    s16 *s;
    s32 v;
    if (p->cur != 0 && (s = p->start) != 0) {
        c = p->cur;
        if (*c == -1) {
            c = s;
            p->cur = c;
            s = p->start;
            v = *c;
            if (p->x18 != v) {
                reset_actor_attack_state();
                gActor->x22 = gCameraGoalNode;
                gActor->x18 = gCameraGoalNode;
                set_actor_state(4);
                return;
            }
            p->cur = s + 1;
            c = s + 1;
        }
        p = gActor;
        v = *c;
        if (p->x18 == v) {
            p->flags &= 0xFFFF7FFF;
            set_actor_state(0x10);
        }
        gActor->x22 = v;
        gActor->x18 = v;
        gActor->cur = gActor->cur + 1;
    }
}

