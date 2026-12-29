extern void set_actor_state(s32);
struct S { char pad[0x80]; f32 f; };
extern struct S *gActor;

s32 func_80272198(f32 arg0, s32 arg1) {
    f32 t = arg0 * arg0;
    if (t < gActor->f) {
        set_actor_state(arg1 & 0xFF);
        return 1;
    }
    return 0;
}

