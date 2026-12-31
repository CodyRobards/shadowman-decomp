extern s32 gFrameTicks;
extern s32 tick_countdown_timer(TimedState44924 *);
extern void complete_state_transition(TimedState44924 *);
extern void play_sound(s32, void *, s32);
extern void transform_vector(f32, f32, f32, f32 *, void *);
/**
 * One step of a timed state machine for an object and its partner (called through a function
 * table, no direct callers). State 1 waits: if the partner's flag at +0x7A is set it drops back
 * to state 0, otherwise once tick_countdown_timer expires it plays sound 0x170 at the partner's
 * position, zeroes the accumulator and enters state 2. State 2 adds gFrameTicks*3 to the
 * accumulator each step, moves the partner's position by that amount rotated by its rotation
 * bytes, and when the accumulator passes the limit at +0x18 it sets the partner flag and enters
 * state 3. State 3 calls complete_state_transition; states 0 and 4 do nothing. Always returns 1.
 */
s32 update_timed_partner_state(TimedState44924 *obj) {
    TimedStatePartner44924 *partner = obj->partner;
    switch (obj->state) {
    case 1:
        if (partner->flag == 0) {
            if (tick_countdown_timer(obj)) {
                play_sound(0x170, &partner->x, 0);
                obj->accumulator = 0;
                obj->state = 2;
            }
        } else {
            obj->state = 0;
        }
        break;
    case 0:
        break;
    case 2: {
        f32 out[3];
        obj->accumulator += gFrameTicks * 3;
        if (obj->limit < obj->accumulator) {
            partner->flag = 1;
            obj->state = 3;
        }
        transform_vector(0.0f, 0.0f, gFrameTicks * 3, out, partner->rotation);
        partner->x += out[0];
        partner->y += out[1];
        partner->z += out[2];
        break;
    }
    case 3:
        complete_state_transition(obj);
        break;
    case 4:
        break;
    }
    return 1;
}
