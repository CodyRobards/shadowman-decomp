extern char *gActor;
extern char *gBody;

f32 get_actor_yaw_difference(void) {
    f32 a = *(f32 *)(gActor + 0x84);
    f32 v = *(f32 *)(gBody + 0x1C) - a;
    if (v < 0.0f) {
        v += *(f32 *)0x213FD8;
    }
    if (*(f32 *)0x213FDC < v) {
        v -= *(f32 *)0x213FDC;
    }
    return v;
}

