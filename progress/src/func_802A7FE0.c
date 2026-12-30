s32 point_in_trigger_volume(f32, f32, s32);
s32 spawn_glow_particle(void *, f32, f32, s32, s32, s32);
s32 play_sound_by_index(void *, s32);
void init_effect_lifetime(void *arg0);
s32 func_802A8040(void *);

void func_802A7FE0(void *arg0)
{
    s32 n;
    f32 *temp;
    __repair_rows: { init_effect_lifetime(arg0); }
if (0) goto __repair_rows;
    spawn_glow_particle((char *)arg0 + 0x54, 2.0f, 300.0f, 0xFC, 0xFF, 0);
    temp = (f32 *)((char *)arg0 + 0x54);
    if (point_in_trigger_volume(*temp, *(f32 *)((char *)arg0 + 0x58), *(s32 *)((char *)arg0 + 0x5C)) == 1) {
        n = 0xF;
      play_sound_by_index(arg0, n);
    } else {
        n = 0xE;
      play_sound_by_index(arg0, n);
    }
}

