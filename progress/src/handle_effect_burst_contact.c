extern void spawn_effect_actor(f32, s32, s32, s32);
extern void play_sound_by_index(void *, s32);
extern void run_contact_callback(void *, void *);
extern void spawn_random_burst_particles(void *);
extern void record_contact_hit(s32, void *, void *);
extern s32 gEffectContactList;
extern s32 gEffectContactIndex;

/**
 * Handles one contact event for an effect instance (dispatched through a class table, no direct
 * callers). Type 1 records the hit on the contacted target, spawns a child effect from the
 * effect-contact globals plus a random particle burst, and plays sound 10; type 2 runs the contacted
 * object's callback and plays sound 9; both clear the state word at +0x30. Any other type, the first
 * time only (flag +0x50 bit 2 clear), increments the counter at +0x51, sets that flag, and plays a
 * burst with sound 9.
 */
void handle_effect_burst_contact(void *effect, s32 contactType, void *contact) {
    s32 var_a1;
    void *target;

    if (contactType == 1) {
        target = *(void **)((u8 *)contact + 8);
        record_contact_hit(*(s32 *)((u8 *)target + 0x6C), target, effect);
        spawn_effect_actor(*(f32 *)0x2163C8, gEffectContactList, gEffectContactIndex, 1);
        spawn_random_burst_particles(effect);
        play_sound_by_index(effect, 0xA);
        *(s32 *)((u8 *)effect + 0x30) = 0;
        return;
    }
    if (contactType == 2) {
        run_contact_callback(effect, contact);
        play_sound_by_index(effect, 9);
        *(s32 *)((u8 *)effect + 0x30) = 0;
        return;
    }
    if (!(*(u8 *)((u8 *)effect + 0x50) & 4)) {
        *(u8 *)((u8 *)effect + 0x51) = (u8)(*(u8 *)((u8 *)effect + 0x51) + 1);
        *(u8 *)((u8 *)effect + 0x50) = (u8)(*(u8 *)((u8 *)effect + 0x50) | 4);
        spawn_random_burst_particles(effect);
        play_sound_by_index(effect, 9);
    }
}

