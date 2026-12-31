typedef struct { u8 pad00[0x54]; f32 position[3]; u8 pad60[0x28]; f32 phase; } GlowEffectObject;
s32 point_in_trigger_volume(f32, f32, s32);
void spawn_glow_particle(void *, s32, s32, s32, s32, s32);
void play_sound_by_index(void *, s32);
void init_effect_lifetime(void *);
extern f32 D_80036DB0;

/**
 * Initialises an effect object's size/lifetime fields, advances the shared
 * phase counter D_80036DB0 by a ROM step and stamps the new phase at +0x88,
 * spawns a glow particle (size 2.0, lifetime 300, colour FC/FF/00) at the
 * object's position (+0x54; the size/lifetime are passed as their float bit
 * patterns, as the original call does), and plays sound 0x43 if that
 * position is inside a trigger volume, otherwise sound 0x42.
 */
void spawn_triggered_glow_effect(GlowEffectObject *effect)
{
  f32 phase;
  s32 soundIndex;
  init_effect_lifetime(effect);
  phase = D_80036DB0 + *(f32 *) 0x2168B4;
  D_80036DB0 = phase;
  effect->phase = phase;
  spawn_glow_particle(effect->position, 0x40000000, 0x43960000, 0xFC, 0xFF, 0);
  if (point_in_trigger_volume(effect->position[0], effect->position[1], *(s32 *) &effect->position[2]) == 1)
  {
    soundIndex = 0x43;
    play_sound_by_index(effect, soundIndex & 0xFF);
  }
  else
  {
    soundIndex = 0x42;
    play_sound_by_index(effect, soundIndex & 0xFF);
  }
}
