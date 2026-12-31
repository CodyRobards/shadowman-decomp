typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad00[0x18];
  Vec3 f18;
  Vec3 f24;
  f32 f30;
  u8 pad34[0x30];
  s32 f64[3];
  u8 f70;
  u8 pad71[0xF];
  s32 f80;
  u8 pad84[0xC];
} Big;
typedef struct 
{
  Vec3 pos;
  f32 fC;
  u8 pad10[0x14];
  Vec3 rot;
  u8 pad30[0x1C];
  f32 f4C;
  u8 pad50[8];
  f32 f58;
  f32 f5C;
  u8 pad60[0x13];
  s8 f73;
} Obj;
u32 random_next(void);
f32 yaw_between_points(void *, void *);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
void add_camera_shake(f32, void *, s32, s32);
s32 get_particle_frame_count(s32);
s32 acquire_object(s32);
s32 get_model(s32, s32);
void spawn_effect_actor(f32, void *, s32, s32);
extern s32 D_2158DC[];
extern void *gView;
extern char gCameraMotion[];
extern f32 gCamera[];
extern f32 gEffectFrameTimes[];
/**
 * Per-frame update for the model 0x1D actor: unless flagged off, turn to face the view,
 * advance/write-wrap its animation frame (model's frame count minus one), and when its cooldown
 * expires and the camera is within range, shake the camera and spawn a random effect from the table,
 * then draw it with model 0xB at the actor's scale.
 */
void update_animated_facing_actor(Obj *actor)
{
  Vec3 deltaToCamera;
  Vec3 effectPos;
  Big drawBlock;
  f32 maxDistSq;
  f32 distSq;
  u32 shakeAmount;
  s32 frameLimit;
  s32 *effectTable;
  if (actor->f73 == 0)
  {
    actor->rot.y = yaw_between_points(actor, gView);
    frameLimit = get_particle_frame_count(0x1D) - 1;
    actor->f58 += actor->f5C * gEffectFrameTimes[1];
    if ((frameLimit != 0) && (((f32) frameLimit) < actor->f58))
    {
      actor->f58 = ((s32) actor->f58) % frameLimit;
    }
    if (actor->fC <= 0.0f)
    {
      deltaToCamera.x = actor->pos.x - gCamera[9];
      deltaToCamera.y = (actor->pos.y - gCamera[10]) + (*((f32 *) 0x215DBC));
      deltaToCamera.z = actor->pos.z - gCamera[11];
      distSq = ((deltaToCamera.x * deltaToCamera.x) + (deltaToCamera.y * deltaToCamera.y)) + (deltaToCamera.z * deltaToCamera.z);
      if (actor->f4C == (*((f32 *) 0x215DC0)))
      {
        effectPos = actor->pos;
        effectPos.y += *((f32 *) 0x215DC4);
        maxDistSq = *((f32 *) 0x215DC8);
        shakeAmount = 0x65;
      }
      else
      {
        maxDistSq = *((f32 *) 0x215DCC);
        shakeAmount = 5;
        effectPos = actor->pos;
      }
      if ((actor->f4C >= (*((f32 *) 0x215DD0))) && (distSq < maxDistSq))
      {
        {
          s32 t = shakeAmount * 100;
          f64 f = t;
          if (t < 0)
          {
            f += *((f64 *) 0x215DD8);
          }
          add_camera_shake(f, actor, 3, 0x16);
        }
        effectTable = D_2158DC;
        spawn_effect_actor(*((f32 *) 0x215DE0), gCameraMotion, effectTable[((s32) random_next()) % 4], 0);
        actor->fC = *((f32 *) 0x215DE4);
      }
    }
    else
    {
      actor->fC -= gEffectFrameTimes[1];
    }
  }
  drawBlock.f80 = acquire_object(0x1D) + (((s32) actor->f58) * 0x10);
  if (drawBlock.f80 != 0)
  {
    drawBlock.f24 = actor->pos;
    drawBlock.f18 = actor->rot;
    drawBlock.f64[0] = get_model(0xB, 0);
    drawBlock.f64[2] = 0;
    drawBlock.f64[1] = 0;
    drawBlock.f30 = actor->f4C;
    drawBlock.f70 = 0xFF;
    set_model_color(0xFF, 0xFF, 0xFF, 0xFF);
    draw_object(&drawBlock, 4, 6, 0);
  }
}


