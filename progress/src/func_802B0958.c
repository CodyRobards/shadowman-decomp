s32 point_in_trigger_volume(f32, f32, s32);
void spawn_glow_particle(void *, s32, s32, s32, s32, s32);
void play_sound_by_index(void *, s32);
void init_effect_lifetime(void *);
extern f32 D_80036DB0;
void func_802B0958(void *arg0)
{
  f32 temp;
  s32 mode;
  init_effect_lifetime(arg0);
  temp = D_80036DB0 + *(f32 *) 0x2168B4;
  D_80036DB0 = temp;
  ((f32 *) arg0)[0x88 / 4] = temp;
  spawn_glow_particle((char *) arg0 + 0x54, 0x40000000, 0x43960000, 0xFC, 0xFF, 0);
  if (point_in_trigger_volume(*(f32 *) ((char *) arg0 + 0x54), *(f32 *) ((char *) arg0 + 0x58), *(s32 *) ((char *) arg0 + 0x5C)) == 1)
  {
    mode = 0x43;
    play_sound_by_index(arg0, mode & 0xFF);
  }
  else
  {
    mode = 0x42;
    play_sound_by_index(arg0, mode & 0xFF);
  }
}
