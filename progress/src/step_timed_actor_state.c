extern s32 tick_countdown_timer(void *);
extern s32 flag_is_set(s32);
extern s32 set_flag(s32);
extern void complete_state_transition(void *);
s32 step_timed_actor_state(void *arg0) {
    s32 v = *(s32 *)((u8 *)arg0 + 8);
    switch ((u32)v) {
    case 1:
        if (tick_countdown_timer(arg0)) {
            void *obj = *(void **)((u8 *)arg0 + 0xC);
            void *p = *(void **)((u8 *)obj + 0x6C);
            switch (*((u8 *)p + 0x38)) {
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
            case 4: *((u16 *)((u8 *)p + 0x96)) = 4; break;
            case 5: *((u16 *)((u8 *)p + 0x96)) = 5; break;
            }
            *(s32 *)((u8 *)arg0 + 8) = 3;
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
