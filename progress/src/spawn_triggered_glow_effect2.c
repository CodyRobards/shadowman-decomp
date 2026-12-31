s32 point_in_trigger_volume(f32, f32, s32);
s32 spawn_glow_particle(s32, f32, f32, s32, s32, s32);
s32 play_sound_by_index(void *, s32);
s32 init_effect_lifetime(void);
extern f32 D_80036DB0;

/**
 * Variant of spawn_triggered_glow_effect: initialises the effect lifetime, advances the shared phase
 * counter D_80036DB0 by the ROM step at 0x216908 and stamps the new phase at effect+0x88, spawns a
 * glow particle (size 2.0, lifetime 300, colour FC/FF/00) at the effect position (+0x54), and plays
 * sound 0x46 if that position is inside a trigger volume, otherwise sound 0x45.
 */
void spawn_triggered_glow_effect2(void *effect) {
    f32 phase;
    s32 soundIndex;

    init_effect_lifetime();
    phase = D_80036DB0 + *(f32 *)0x216908;
    D_80036DB0 = phase;
    *(f32 *)((u8 *)effect + 0x88) = phase;
    spawn_glow_particle((s32)((u8 *)effect + 0x54), 2.0f, 300.0f, 0xFC, 0xFF, 0);
    if (point_in_trigger_volume(*(f32 *)((u8 *)effect + 0x54), *(f32 *)((u8 *)effect + 0x58), *(s32 *)((u8 *)effect + 0x5C)) == 1) {
        soundIndex = 0x46;
      play_sound_by_index(effect, soundIndex);
    } else {
        soundIndex = 0x45;
      play_sound_by_index(effect, soundIndex);
    }
}

