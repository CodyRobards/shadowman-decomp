extern void spawn_effect_actor(f32, s32, s32, s32);
extern void play_sound_by_index(void *, s32);
extern void run_contact_callback(void *, void *);
extern void spawn_random_burst_particles(void *);
extern void record_contact_hit(s32, void *, void *);
extern s32 gEffectContactList;
extern s32 gEffectContactIndex;

void handle_effect_burst_contact(void *arg0, s32 arg1, void *arg2) {
    s32 var_a1;
    void *temp_a1;

    if (arg1 == 1) {
        temp_a1 = *(void **)((u8 *)arg2 + 8);
        record_contact_hit(*(s32 *)((u8 *)temp_a1 + 0x6C), temp_a1, arg0);
        spawn_effect_actor(*(f32 *)0x2163C8, gEffectContactList, gEffectContactIndex, 1);
        spawn_random_burst_particles(arg0);
        play_sound_by_index(arg0, 0xA);
        *(s32 *)((u8 *)arg0 + 0x30) = 0;
        return;
    }
    if (arg1 == 2) {
        run_contact_callback(arg0, arg2);
        play_sound_by_index(arg0, 9);
        *(s32 *)((u8 *)arg0 + 0x30) = 0;
        return;
    }
    if (!(*(u8 *)((u8 *)arg0 + 0x50) & 4)) {
        *(u8 *)((u8 *)arg0 + 0x51) = (u8)(*(u8 *)((u8 *)arg0 + 0x51) + 1);
        *(u8 *)((u8 *)arg0 + 0x50) = (u8)(*(u8 *)((u8 *)arg0 + 0x50) | 4);
        spawn_random_burst_particles(arg0);
        play_sound_by_index(arg0, 9);
    }
}

