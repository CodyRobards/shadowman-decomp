typedef struct A {
    u8 pad0[8];
    s32 state;
    struct B *b;
    u8 pad10[8];
    s32 lim;
    s32 d;
    u8 pad20[0x18];
    s32 acc;
} A;
typedef struct B {
    u8 pad[0x1C];
    f32 x;
    u8 pad2[0x7A-0x20];
    s16 flag;
} B;
extern s32 tick_countdown_timer(A *a);
extern void complete_state_transition(A *a);

/**
 * One step of the fixed-step timed partner state machine (called through
 * a function table). State 1 waits: while the partner flag at +0x7A is 1,
 * once tick_countdown_timer expires it zeroes the accumulator and enters
 * state 2; otherwise it drops back to state 0. State 2 adds the absolute
 * value of the object's step field at +0x1C to the accumulator, moves the
 * partner's x by that step, and enters state 3 when the accumulator
 * reaches the limit at +0x18. State 3 calls complete_state_transition and
 * clears the partner flag; states 0 and 4 do nothing. Always returns 1.
 */
s32 update_timed_partner_state_fixed_step(A *obj) {
    B *partner = obj->b;
    switch (obj->state) {
    case 1:
        if (partner->flag == 1) {
            if (tick_countdown_timer(obj)) {
                obj->acc = 0;
                obj->state = 2;
            }
        } else {
            obj->state = 0;
        }
        break;
    case 0:
        break;
    case 2: {
        s32 step = obj->d;
        s32 accumulated = obj->acc;
        if (step < 0) step = -step;
        accumulated += step;
        obj->acc = accumulated;
        partner->x += (f32)obj->d;
        if (obj->acc >= obj->lim) obj->state = 3;
        break;
    }
    case 3:
        complete_state_transition(obj);
        partner->flag = 0;
        break;
    case 4:
        break;
    }
    return 1;
}
