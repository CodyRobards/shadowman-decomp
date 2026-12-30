extern char *gActor;
void set_actor_state(u8 arg0);

s32 set_actor_state_if_target_in_range(f32 arg0, u8 arg1) {
    f32 v = *(f32 *)(gActor + 0x80);
    s32 r = 0;
    if (v < arg0 * arg0 && 0.0f < v) {
        set_actor_state(arg1);
        r = 1;
    }
    return r;
}

