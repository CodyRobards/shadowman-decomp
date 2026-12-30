s32 point_in_trigger_volume(f32, f32, s32);
s32 play_sound_by_index(void *, s32);
void init_effect_lifetime(void *arg0);
s32 func_802A8518(void *);

void func_802A84D8(void *arg0)
{
    init_effect_lifetime(arg0);
    if (point_in_trigger_volume(*(f32 *)((char *)arg0 + 0x54), *(f32 *)((char *)arg0 + 0x58), *(s32 *)((char *)arg0 + 0x5C)) == 1) {
        play_sound_by_index(arg0, 0x19);
    } else {
        play_sound_by_index(arg0, 0x18);
    }
}

