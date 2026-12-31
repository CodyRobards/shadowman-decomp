s32 point_in_trigger_volume(f32, f32, s32);
s32 spawn_glow_particle(void *, f32, f32, s32, s32, s32);
s32 play_sound_by_index(void *, s32);
void init_effect_lifetime(void *arg0);
s32 func_802A8040(void *);

/**
 * Effect spawn callback (called through a class function pointer, no direct
 * callers): initialises the effect lifetime, spawns a glow particle (size 2,
 * lifetime 300, colour FC/FF/00) at the effect position (+0x54), then plays
 * sound index 15 if that position is inside a trigger volume, otherwise sound
 * index 14, both at the effect position.
 */
void init_glow_effect_and_play_sound(void *effect)
{
    s32 soundIndex;
    f32 *position;
    __repair_rows: { init_effect_lifetime(effect); }
if (0) goto __repair_rows;
    spawn_glow_particle((char *)effect + 0x54, 2.0f, 300.0f, 0xFC, 0xFF, 0);
    position = (f32 *)((char *)effect + 0x54);
    if (point_in_trigger_volume(*position, *(f32 *)((char *)effect + 0x54 + 4), *(s32 *)((char *)effect + 0x5C)) == 1) {
        soundIndex = 0xF;
      play_sound_by_index(effect, soundIndex);
    } else {
        soundIndex = 0xE;
      play_sound_by_index(effect, soundIndex);
    }
}
