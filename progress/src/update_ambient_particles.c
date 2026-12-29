typedef struct { f32 x, y, z; } Vec_2A241C;
typedef struct { u8 pad0[0x54]; f32 unk54; f32 unk58; } Part_2A241C;
typedef struct { s32 kind; s32 state; u8 pad8[0x10]; f32 amount; } Fx_2A241C;
s32 randomNext(void);
f32 randomOffset(f32);
f32 randomScaled(f32);
void transform_motion_point(void *, u32, void *, Vec_2A241C *);
Part_2A241C *spawn_ambient_particle(Vec_2A241C *, Vec_2A241C *, s32);
void spawn_effect(s32, Vec_2A241C *, Vec_2A241C *, f32, f32, s32);
void spawn_scatter_particle(Vec_2A241C *, Vec_2A241C *, f32, f32, s32);
extern u8 D_80036B1C[];
extern u32 D_80036B2C[];
extern s32 D_8005E6E8[];
extern u8 gCameraMotion[];
extern s16 gMotionFrameCount;
extern Fx_2A241C gAmbientFx;
extern s32 gAmbientMode;
extern f32 gAmbientAmount;
extern f32 gEffectDelta;

void update_ambient_particles(void)
{
  Vec_2A241C offset;
  Vec_2A241C origin;
  Vec_2A241C velocity;
  u32 count;
  u32 i;
  s32 effect;
  f32 x;
  Part_2A241C *part;

  switch (gAmbientMode)
  {
    case 3:
    case 9:
      count = gAmbientAmount * 0.22f;
      for (i = 0; i < count; i++)
      {
        transform_motion_point(gCameraMotion, D_80036B2C[i], D_80036B1C, &origin);
        offset = origin;
        offset.x += randomOffset(15.0f);
        offset.y += randomOffset(15.0f);
        offset.z += randomOffset(15.0f);
        velocity.x = velocity.z = 0.0f;
        velocity.y = randomScaled(2.0f) + 0.5f;
        if (randomNext() % 10 >= 5)
        {
          spawn_scatter_particle(&origin, &velocity, 0.9f, 15.0f, 2);
        }
        else
        {
          effect = 0xF;
          if (gAmbientFx.kind == 1) effect = 0x2C;
          x = randomScaled(4.0f) + 0.2f;
          spawn_effect(effect, &origin, &velocity, x, randomScaled(0.6f) + 0.2f, 1);
        }
        if (randomNext() % 10 >= 9)
        {
          if (gAmbientFx.kind == 1)
          {
            x = randomScaled(8.0f) + 1.4f;
            spawn_effect(0x2B, &origin, &velocity, x, randomScaled(0.4f) + 0.1f, 1);
          }
          else
          {
            x = randomScaled(8.0f) + 1.4f;
            spawn_effect(3, &origin, &velocity, x, randomScaled(0.4f) + 0.1f, 1);
          }
        }
      }
      break;
    case 0xA:
      count = gMotionFrameCount;
      for (i = 0; i < count; i++)
      {
        if (randomScaled(10.0f) > 9.0f)
        {
          transform_motion_point(gCameraMotion, i, D_80036B1C, &origin);
          offset = origin;
          offset.x += randomOffset(15.0f);
          offset.y += randomOffset(15.0f);
          offset.z += randomOffset(15.0f);
          velocity.x = velocity.z = 0.0f;
          velocity.y = randomScaled(2.0f) + 0.5f;
          part = spawn_ambient_particle(&origin, &velocity, D_8005E6E8[0]);
          if (part != NULL)
          {
            part->unk58 = 0.0f;
            part->unk54 = 30.0f;
          }
        }
      }
      break;
    default:
      return;
  }
  if (gAmbientFx.amount < 100.0f) gAmbientFx.amount += gEffectDelta;
  if (gAmbientFx.amount > 100.0f) gAmbientFx.amount = 100.0f;
}
