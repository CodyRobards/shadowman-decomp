typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} VecA550;
typedef struct 
{
  u8 pad00[0x24];
  VecA550 pos;
  u8 pad30[0x3C];
  s32 *mode;
} ActorA550;
typedef struct 
{
  u8 pad00[8];
  ActorA550 *actor;
} ObjectA550;
extern void *gLoadedObject;
extern u8 D_80036B9C[];
extern VecA550 gBeamOffsets[];
extern void *gBeamSounds[];
extern VecA550 gBeamSoundPos[];
extern s32 gLevelId;
extern s32 gUpdateFlags;
extern u8 gFreezeUpdates;
void *play_sound_at(void *, s32, u16);
u32 random_next(void);
void draw_line(VecA550 *, VecA550 *, f32, s32, s32, s32, s32, u8 *);
f32 random_offset(f32);
f32 random_scaled(f32);
void update_actor(void);
void spawn_effect_particle_full(VecA550 *, VecA550 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);

/**
 * Per-frame behavior for the beam actor: runs the generic actor update, then mode 1 draws a
 * white vertical beam above the actor, while mode 2 adds five purple spokes to fixed points
 * around it, starts a looping sound at each point that has none yet, and spawns purple particle
 * bursts there (the point ring is mirrored in levels 3 and 19).
 */
void update_actor_beam(ObjectA550 *obj)
{
  ActorA550 *actor;
  if (gFreezeUpdates != 0)
  {
    return;
  }
  update_actor();
  if (!(gUpdateFlags & 2))
  {
    return;
  }
  actor = obj->actor;
  switch (*actor->mode)
  {
    case 1:
    {
      VecA550 upper;
      VecA550 lower;
      u8 colors[8];
      upper = actor->pos;
      upper.y += 400.0f;
      gLoadedObject = D_80036B9C;
      lower = actor->pos;
      colors[0] = 255;
      colors[1] = 255;
      colors[2] = 255;
      colors[3] = 255;
      colors[4] = 255;
      colors[5] = 255;
      colors[6] = 255;
      colors[7] = 0;
      lower.y -= 200.0f;
      draw_line(&lower, &upper, 8.0f, 0, 60, 2, 0, colors);
      break;
    }

    case 2:
    {
      VecA550 point;
      VecA550 pad68;
      VecA550 velocity;
      VecA550 upper;
      VecA550 lower;
      u8 colors[8];
      u8 reverse = 0;
      u32 i;
      if ((gLevelId == 3) || (gLevelId == 0x13))
      {
        reverse = 1;
      }
      upper = actor->pos;
      upper.y += 400.0f;
      gLoadedObject = D_80036B9C;
      lower = actor->pos;
      colors[0] = 255;
      colors[1] = 255;
      colors[2] = 255;
      colors[3] = 255;
      colors[4] = 255;
      colors[5] = 255;
      colors[6] = 255;
      colors[7] = 0;
      lower.y -= 200.0f;
      draw_line(&lower, &upper, 8.0f, 0, 60, 2, 0, colors);
      colors[0] = 200;
      colors[1] = 0;
      colors[2] = 255;
      colors[3] = 0;
      colors[4] = 200;
      colors[5] = 0;
      colors[6] = 255;
      colors[7] = 85;
      for (i = 0; i < 5; i++)
      {
        point.x = actor->pos.x + gBeamOffsets[i].x;
        point.y = actor->pos.y + gBeamOffsets[i].y;
        if (reverse)
        {
          point.z = actor->pos.z - gBeamOffsets[i].z;
        }
        else
        {
          point.z = actor->pos.z + gBeamOffsets[i].z;
        }
        if (gBeamSounds[i] == NULL)
        {
          gBeamSoundPos[i] = point;
          gBeamSounds[i] = play_sound_at(&gBeamSoundPos[i], 0x7F, 0xE8);
        }
        gLoadedObject = D_80036B9C;
        draw_line(&actor->pos, &point, random_offset(1.5f) + 6.0f, 0, 60, 2, 0, colors);
        velocity.x = random_offset(1.0f);
        velocity.y = random_scaled(0.2f);
        velocity.z = random_offset(1.0f);
        spawn_effect_particle_full(&point, &velocity, 0.96f, random_scaled(2.0f) + 4.0f, random_scaled(10.0f) + 30.0f, 0x1C, (f32) (((s32) random_next()) % 3), 200, 0, 255, 0);
      }
      break;
    }

  }
}
