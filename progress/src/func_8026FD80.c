void set_actor_state(s32);
extern char *gActor;

s32 func_8026FD80(f32 arg0, s32 arg1) {
    s32 a0 = 4;
    if (*(s32 *)(gActor + 0xC) == 0) {
        if (*(f32 *)(gActor + 0x80) < arg0 * arg0) {
            *(s8 *)(gActor + 0x54) = 0;
            a0 = arg1 & 0xFF;
        } else {
            return 0;
        }
    }
    set_actor_state(a0);
    return 1;
}

