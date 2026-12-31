void run_contact_callback(void *arg0, s32 arg1);
void spawn_impact_particle_burst(void *arg0);

/**
 * Effect contact handler, called through a pointer/table. Contact type 2 runs the contact callback
 * with the contact object. Then, on first contact only (state byte at +0x51 is 0), it sets that byte
 * to 1, saves the lifetime floats at +0x30/+0x2C into +0x60/+0x64, zeroes +0x30/+0x2C, and spawns a
 * one-shot impact particle burst at the effect.
 */
void on_effect_contact_spawn_impact_burst(u8 *effect, s32 contactType, s32 contactArg) {
    f32 zero;
    if (contactType == 2) {
        run_contact_callback(effect, contactArg);
    }
    if (*(s8 *)(effect + 0x51) == 0) {
        effect[0x51] = effect[0x51] + 1;
        *(f32 *)(effect + 0x60) = *(f32 *)(effect + 0x30);
        *(f32 *)(effect + 0x64) = *(f32 *)(effect + 0x2C);
        zero = 0.0f;
        *(f32 *)(effect + 0x30) = zero;
        *(f32 *)(effect + 0x2C) = zero;
        spawn_impact_particle_burst(effect);
    }
}
