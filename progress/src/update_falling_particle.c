typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} ParticleVec3;
typedef struct
{
  ParticleVec3 pos;
  u8 pad0C[0x10];
  f32 velocityY;
  u8 pad20[4];
  ParticleVec3 rot;
  u8 pad30[0x1C];
  f32 scale;
  f32 life;
  f32 timer;
  u8 pad58[0x14];
  s32 type;
  u8 pad70[3];
  s8 state;
} ParticleObj;
typedef struct
{
  u8 head[0x18];
  ParticleVec3 rot;
  ParticleVec3 pos;
  f32 scale;
  f32 mtx[4][3];
  s32 model;
  s32 unk68;
  s32 unk6C;
  u8 alpha;
  u8 pad71[0xF];
  s32 tex;
  u8 pad84[0xC];
} EffectDrawObject;
typedef struct
{
  u8 pad[0x14];
  f32 dt;
} EffectTimerState;
typedef struct
{
  s32 a;
  s32 b;
  s32 textureIndex;
  s32 d;
} ModelInfo;
extern EffectTimerState gEffectState;
extern ModelInfo gModelTable[];
void move_object_with_collision(ParticleObj *);
s32 acquire_object(s32);
s32 get_model(s32, s32);
void build_euler_matrix(ParticleVec3 *, f32 (*)[3]);
void multiply_matrix(f32 (*)[3], f32 (*)[3], f32 (*)[3]);
void set_model_color(s32, s32, s32, s32);
void draw_object(EffectDrawObject *, s32, s32, s32);

/**
 * Per-frame update and draw for a falling-particle effect object. The timer counts down; in
 * state 0 the particle falls under gravity and moves with collision, in state 1 it waits for
 * the timer to expire before resetting its life and advancing, and in state 2 it is drawn
 * scaled up by elapsed life with a fading alpha instead of its normal rotation matrix.
 */
void update_falling_particle(ParticleObj *obj)
{
  EffectDrawObject drawObj;
  f32 m[4][3];
  u32 i;
  obj->timer -= gEffectState.dt;
  if (obj->timer <= 0.0f)
  {
    obj->timer = 0.0f;
  }
  if (obj->state == 0)
  {
    move_object_with_collision(obj);
    obj->velocityY -= gEffectState.dt * (*((f32 *) 0x215C70));
  }
  else
    if (obj->state == 1)
  {
    if (obj->timer <= 0.0f)
    {
      obj->timer = (obj->life = *((f32 *) 0x215C74));
      obj->state++;
    }
  }
  drawObj.tex = acquire_object(gModelTable[obj->type].textureIndex);
  if (drawObj.tex != 0)
  {
    do { drawObj.pos = obj->pos;
    drawObj.rot = obj->rot;
    drawObj.model = get_model(obj->type, 0);
    drawObj.unk68 = 0;
    drawObj.unk6C = 0;
    if (obj->state == 0)
    {
      drawObj.alpha = 0xFF;
    }
    else
    {
      f32 alphaFloat = (obj->timer / obj->life) * (*((f32 *) 0x215C78));
      f32 limit = *((f32 *) 0x215C7C);
      u32 alphaValue;
      if (!(limit <= alphaFloat))
      {
        alphaValue = (s32) alphaFloat;
      }
      else
      {
        alphaValue = ((s32) (alphaFloat - limit)) | 0x80000000;
      }
      drawObj.alpha = alphaValue;
    }
    drawObj.scale = obj->scale;
    build_euler_matrix(&drawObj.rot, drawObj.mtx); } while (0);
    if (obj->state != 2)
    {
      draw_object(&drawObj, 2, 4, -1);
    }
    else
    {
      for (i = 0; i < 12; i++)
      {
        m[0][i] = 0.0f;
      }

      m[0][0] = ((obj->life - obj->timer) * (*((f32 *) 0x215C80))) + (*((f32 *) 0x215C84));
      m[1][1] = *((f32 *) 0x215C84);
      m[2][2] = ((obj->life - obj->timer) * (*((f32 *) 0x215C80))) + (*((f32 *) 0x215C84));
      multiply_matrix(drawObj.mtx, m, drawObj.mtx);
      drawObj.mtx[3][0] = (drawObj.mtx[3][1] = (drawObj.mtx[3][2] = 0.0f));
      set_model_color(drawObj.alpha, 0xFF, 0xFF, 0xFF);
      draw_object(&drawObj, 6, 6, -1);
    }
  }
}
