extern s32 set_actor_state(s32);
extern f32 absolute_yaw_difference(f32, f32);
extern u8 *gBody;
extern u8 *gActor;

s32 set_actor_state_if_yaw_changed(f32 arg0, s32 arg1) {
    f32 b = (f32) *(u16 *)(gActor + 0x2C);
    if (arg0 <= absolute_yaw_difference(*(f32 *)(gBody + 0x1C), b)) {
        set_actor_state(arg1 & 0xFF);
        return 1;
    }
    return 0;
}

