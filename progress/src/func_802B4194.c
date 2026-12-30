void run_contact_callback(void *arg0, s32 arg1);
void spawn_impact_particle_burst(void *arg0);

void func_802B4194(u8 *arg0, s32 arg1, s32 arg2) {
    f32 zero;
    if (arg1 == 2) {
        run_contact_callback(arg0, arg2);
    }
    if (*(s8 *)(arg0 + 0x51) == 0) {
        arg0[0x51] = arg0[0x51] + 1;
        *(f32 *)(arg0 + 0x60) = *(f32 *)(arg0 + 0x30);
        *(f32 *)(arg0 + 0x64) = *(f32 *)(arg0 + 0x2C);
        zero = 0.0f;
        *(f32 *)(arg0 + 0x30) = zero;
        *(f32 *)(arg0 + 0x2C) = zero;
        spawn_impact_particle_burst(arg0);
    }
}

