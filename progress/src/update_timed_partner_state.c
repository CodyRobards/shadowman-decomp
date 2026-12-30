typedef struct { u8 pad0[0x24]; f32 x, y, z; u8 pad30[4]; u8 rot[0x46]; s16 flag; } B_44924;
typedef struct { u8 pad0[8]; s32 state; B_44924 *b; u8 pad10[8]; s32 lim; u8 pad1C[0x1C]; s32 acc; } A_44924;
extern s32 gFrameTicks;
extern s32 tick_countdown_timer(A_44924 *);
extern void complete_state_transition(A_44924 *);
extern void playSound(s32, void *, s32);
extern void transformVector(f32, f32, f32, f32 *, void *);
s32 update_timed_partner_state(A_44924 *a) {
    B_44924 *b = a->b;
    switch (a->state) {
    case 1:
        if (b->flag == 0) {
            if (tick_countdown_timer(a)) {
                playSound(0x170, &b->x, 0);
                a->acc = 0;
                a->state = 2;
            }
        } else {
            a->state = 0;
        }
        break;
    case 0:
        break;
    case 2: {
        f32 out[3];
        a->acc += gFrameTicks * 3;
        if (a->lim < a->acc) {
            b->flag = 1;
            a->state = 3;
        }
        transformVector(0.0f, 0.0f, gFrameTicks * 3, out, b->rot);
        b->x += out[0];
        b->y += out[1];
        b->z += out[2];
        break;
    }
    case 3:
        complete_state_transition(a);
        break;
    case 4:
        break;
    }
    return 1;
}
