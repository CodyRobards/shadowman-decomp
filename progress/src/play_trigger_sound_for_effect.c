s32 point_in_trigger_volume(f32, f32, s32);
s32 play_sound_by_index(void *, s32);
void init_effect_lifetime(void *arg0);
s32 func_802A8518(void *);

/* Initialise the effect's lifetime, then play sound index 0x19 if the
 * effect position at +0x54 is inside a trigger volume, else index 0x18.
 * The z coordinate is passed as s32 bits, as in the original call. */
void play_trigger_sound_for_effect(void *effect)
{
    init_effect_lifetime(effect);
    if (point_in_trigger_volume(*(f32 *)((char *)effect + 0x54), *(f32 *)((char *)effect + 0x58), *(s32 *)((char *)effect + 0x5C)) == 1) {
        play_sound_by_index(effect, 0x19);
    } else {
        play_sound_by_index(effect, 0x18);
    }
}
