extern s32 tick_countdown_timer(void *);
extern s32 flag_is_set(s32);
extern s32 set_flag(s32);
extern void complete_state_transition(void *);

/**
 * Steps a timed actor's state machine by one tick. Always returns 1.
 *
 * Called through a pointer/table as the actor's per-frame update. In
 * state 1 it waits for the actor's countdown timer (tick_countdown_timer,
 * fields at +0x30/+0x34) to expire, then looks at the linked object's
 * data byte at +0x38: subtypes 1, 2 and 3 set game flags 0x67, 0x68 and
 * 0x69 (if not already set), while subtypes 4 and 5 write 4 or 5 into
 * the u16 at data+0x96. Either way the actor then advances to state 3,
 * which hands over to complete_state_transition. States 0 and 2 do
 * nothing.
 */
s32 step_timed_actor_state(void *actor) {
    s32 state = *(s32 *)((u8 *)actor + 8);
    switch ((u32)state) {
    case 1:
        if (tick_countdown_timer(actor)) {
            void *linkedObject = *(void **)((u8 *)actor + 0xC);
            void *objectData = *(void **)((u8 *)linkedObject + 0x6C);
            switch (*((u8 *)objectData + 0x38)) {
            case 0: break;
            case 1:
                if (!flag_is_set(0x67)) set_flag(0x67);
                break;
            case 2:
                if (!flag_is_set(0x68)) set_flag(0x68);
                break;
            case 3:
                if (!flag_is_set(0x69)) set_flag(0x69);
                break;
            case 4: *((u16 *)((u8 *)objectData + 0x96)) = 4; break;
            case 5: *((u16 *)((u8 *)objectData + 0x96)) = 5; break;
            }
            *(s32 *)((u8 *)actor + 8) = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(actor);
        break;
    }
    return 1;
}
