s32 point_in_trigger_volume(f32, f32, s32);
s32 spawn_glow_particle(s32, f32, f32, s32, s32, s32);
s32 play_sound_by_index(void *, s32);
s32 init_effect_lifetime(void);
extern f32 D_80036DB0;

void func_802B0F10(void *arg0) {
    f32 temp_fv0;
    s32 mode;

    init_effect_lifetime();
    temp_fv0 = D_80036DB0 + *(f32 *)0x216908;
    D_80036DB0 = temp_fv0;
    *(f32 *)((u8 *)arg0 + 0x88) = temp_fv0;
    spawn_glow_particle((s32)((u8 *)arg0 + 0x54), 2.0f, 300.0f, 0xFC, 0xFF, 0);
    if (point_in_trigger_volume(*(f32 *)((u8 *)arg0 + 0x54), *(f32 *)((u8 *)arg0 + 0x58), *(s32 *)((u8 *)arg0 + 0x5C)) == 1) {
        mode = 0x46;
      play_sound_by_index(arg0, mode);
    } else {
        mode = 0x45;
      play_sound_by_index(arg0, mode);
    }
}

