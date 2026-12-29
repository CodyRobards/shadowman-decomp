f32 func_8011B7E0(f32, f32);
f32 randomOffset(f32);
f32 randomScaled(f32);
void build_euler_matrix(f32 *, f32 (*)[3]);
s32 spawn_effect(s32, f32 *, s32 *, f32, f32, s32);
s32 spawn_scaled_particle(f32 *, s32 *, f32, f32);
s32 run_contact_callback(void *, void *);
s32 play_contact_sound(void *);
s32 lookup_effect_kind(u8);
s32 record_contact_hit(void *, void *, void *);
extern s32 D_80036B1C;
extern s32 gLevelOrigin;
extern s32 gSweepState;
typedef struct { f32 x, y, z; } Vec3;
extern Vec3 gEffectContactPos;
inline static char *inline_fn()
{
  return (char *) (&gSweepState);
}

void func_802A811C(void *arg0, s32 arg1, void *arg2)
{
  f32 sp18[3];
  f32 sp28[3];
  f32 sp38[3];
  f32 sp48[4];
  f32 sp58[12];
  f32 sp88[3];
  volatile f32 sp98;
  f32 strength;
  f32 temp_f0;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f11;
  f32 temp_f12;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f20_3;
  f32 temp_f20_4;
  f32 temp_f21;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f9;
  f32 temp_f9_2;
  void *temp_a1;
  void *temp_s0;
  void *temp_s0_2;
  if (arg1 == 1)
  {
    temp_a1 = *((void **) (((char *) arg2) + 8));
    temp_s0 = *((void **) (((char *) temp_a1) + 0x6C));
    record_contact_hit(temp_s0, temp_a1, arg0);
    *(Vec3 *)sp88 = gEffectContactPos;
    if (lookup_effect_kind(*((u8 *) (((char *) temp_s0) + 0x40))) != 2)
    {
      temp_f20 = *((f32 *) 0x216320);
      sp88[0] += randomOffset(temp_f20);
      sp88[1] += randomOffset(temp_f20);
      sp88[2] += randomOffset(temp_f20);
      temp_f21 = randomScaled(*((f32 *) 0x216324)) + (*((f32 *) 0x216328));
      temp_f20_2 = *((f32 *) 0x21632C);
      spawn_scaled_particle(sp88, &D_80036B1C, temp_f21, randomScaled(temp_f20_2) + temp_f20_2);
      *((s32 *) (((char *) arg0) + 0x30)) = 0;
      return;
    }
    temp_f20_3 = *((f32 *) 0x216330);
    sp88[0] += randomOffset(temp_f20_3);
    sp88[1] += randomOffset(temp_f20_3);
    sp88[2] += randomOffset(temp_f20_3);
    temp_f20_4 = randomScaled(*((f32 *) 0x216334)) + (*((f32 *) 0x216338));
    spawn_effect(0x2D, sp88, &D_80036B1C, temp_f20_4, randomScaled(*((f32 *) 0x21633C)) + (*((f32 *) 0x216340)), arg1);
    *((s32 *) (((char *) arg0) + 0x30)) = 0;
    return;
  }
  if (arg1 == 2)
  {
    sp28[0] = *((f32 *) (inline_fn() + 0x80));
    sp28[1] = *((f32 *) (inline_fn() + 0x84));
    sp28[2] = *((f32 *) (inline_fn() + 0x88));
    spawn_effect(5, sp28, NULL, 2.0f, *((f32 *) 0x216344), 3);
    run_contact_callback(arg0, arg2);
    *((s32 *) (((char *) arg0) + 0x30)) = 0;
  }
  else
    if (arg1 == 0)
  {
    temp_s0_2 = (*((s32 *) (((char *) (*((s32 **) (((char *) arg2) + 0)))) + 0x1C))) + ((*((u16 *) (((char *) (*((s32 **) (((char *) arg2) + 4)))) + 8))) * 0x10);
    temp_f12 = *((f32 *) (((char *) temp_s0_2) + 0));
    temp_f0 = *((f32 *) (((char *) temp_s0_2) + 8));
    temp_f12 = __builtin_sqrtf((temp_f12 * temp_f12) + (temp_f0 * temp_f0));
    sp18[0] = func_8011B7E0(temp_f12, -(*((f32 *) (((char *) temp_s0_2) + 4))));
    sp18[1] = func_8011B7E0(-(*((f32 *) (((char *) temp_s0_2) + 0))), -(*((f32 *) (((char *) temp_s0_2) + 8))));
    sp18[2] = 0;
    build_euler_matrix(sp18, sp58);
    temp_f9 = (*((f32 *) (inline_fn() + 0x80))) - (*((f32 *) (((char *) (&gLevelOrigin)) + 0)));
    sp28[0] = *((f32 *) (inline_fn() + 0x80));
    sp28[1] = *((f32 *) (inline_fn() + 0x84));
    sp28[2] = *((f32 *) (inline_fn() + 0x88));
    sp38[0] = *((f32 *) (inline_fn() + 0x80));
    temp_f2 = (*((f32 *) (inline_fn() + 0x84))) - (*((f32 *) (((char *) (&gLevelOrigin)) + 4)));
    sp38[1] = *((f32 *) (inline_fn() + 0x84));
    sp38[2] = *((f32 *) (inline_fn() + 0x88));
    temp_f11 = (*((f32 *) (inline_fn() + 0x88))) - (*((f32 *) (((char *) (&gLevelOrigin)) + 8)));
    sp38[0] = temp_f9;
    sp38[1] = temp_f2;
    sp38[2] = temp_f11;
    temp_f0 = *((f32 *) (((char *) temp_s0_2) + 0));
    sp48[0] = temp_f0;
    temp_f0_3 = *((f32 *) (((char *) temp_s0_2) + 4));
    sp48[1] = temp_f0_3;
    temp_f0_4 = *((f32 *) (((char *) temp_s0_2) + 8));
    sp48[2] = temp_f0_4;
    temp_f2_2 = *((f32 *) (((char *) temp_s0_2) + 0xC));
    temp_f9_2 = ((((temp_f9 * temp_f0) + (temp_f2 * temp_f0_3)) + (temp_f11 * temp_f0_4)) + temp_f2_2) * (*((f32 *) 0x216348));
    sp48[3] = temp_f2_2;
    sp28[0] = (*((f32 *) (inline_fn() + 0x80))) - ((*((f32 *) (((char *) temp_s0_2) + 0))) * temp_f9_2);
    sp28[1] = (*((f32 *) (inline_fn() + 0x84))) - ((*((f32 *) (((char *) temp_s0_2) + 4))) * temp_f9_2);
    sp28[2] = (*((f32 *) (inline_fn() + 0x88))) - ((*((f32 *) (((char *) temp_s0_2) + 8))) * temp_f9_2);
    strength = *(f32 *)0x21634C;
    sp98 = temp_f9_2;
    spawn_effect(5, sp28, NULL, 2.0f, strength, 3);
    if (!((*((u8 *) (((char *) arg0) + 0x50))) & 4))
    {
      play_contact_sound(arg0);
      *((u8 *) (((char *) arg0) + 0x50)) = (u8) ((*((u8 *) (((char *) arg0) + 0x50))) | 4);
    }
  }
  *((s32 *) (((char *) arg0) + 0x30)) = 0;
}
