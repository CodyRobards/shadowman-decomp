#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} ParticleVec;
typedef struct 
{
  s32 index;
  u32 count;
  ParticleVec points[15];
} ParticleTrail;
typedef struct 
{
  ParticleVec position;
  ParticleVec local;
  ParticleVec velocity;
  ParticleVec angles;
  ParticleVec angularVelocity;
  u8 pad3C[8];
  ParticleTrail *trail;
  u8 pad48[8];
  f32 lifetime;
  f32 remaining;
  u8 pad58[0x1B];
  s8 state;
} Particle;
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
  u16 flag;
  s16 s;
  s16 t;
  u32 rgba;
} TrailVertex;
typedef struct 
{
  u8 pad[4];
  u8 width;
  u8 height;
} ParticleTexture;
typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} ParticleColor;
typedef struct 
{
  u8 pad[0x14];
  f32 dt;
} ParticleClock;
typedef struct 
{
  u8 pad[0x24];
  ParticleVec position;
} ParticleTarget;
extern ParticleTexture *D_8002C1B0;
extern ParticleTarget D_80075568;
extern ParticleClock D_8007DB78;
void *func_80103878(s32, s32, s32);
TrailVertex *func_8021E37C(s32);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, ParticleTexture *);
void func_80222D10(TrailVertex *, u32, s32, ParticleTexture *, void *);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_80239C38(void *, void *);
ParticleTexture *func_80296738(s32);
void *func_8029B6C4(void *, f32 *);
inline static float inline_fn(f32 arg0, f32 arg1)
{
  return 2.0f * (arg0 / arg1);
}

void func_8029931C(Particle *p, Particle *parent)
{
  ParticleColor colors[4];
  ParticleVec position;
  ParticleVec direction;
  ParticleVec upper;
  ParticleVec lower;
  ParticleVec matrix[3];
  u32 alpha;
  u32 firstAlpha, secondAlpha, alphaResult;
  ParticleTrail *trail = p->trail;
  f32 scale;
  f32 alphaValue;
  ParticleColor *color;
  ParticleTexture *texture;
  TrailVertex *vertices;
  volatile long long pad;
  TrailVertex *v;
  ParticleTrail *point;
  s32 index_1;
  s32 index_2;
  u32 i;
  u32 i_b;
  

  f32 spread;
  f32 spreadStep;
  f32 fade;
  f32 fadeStep;
  f32 randomRange;
  f32 accel_0;
  f32 accel_1_1;
  f32 accel_1_2;
  f32 jitter;
  f32 temp2;
  switch (parent->state)
  {
    case 0:
      p->angles.x += p->angularVelocity.x;
      p->angles.y += p->angularVelocity.y;
      p->angles.z += p->angularVelocity.z;
      func_80239C38(&p->angles, matrix);
    {
      ParticleVec *local;
      f32 x;
      f32 y;
      f32 z;
      local = &p->local;
      x = local->x;
      y = local->y;
      z = local->z;
      p->position.x = ((x * matrix[0].x) + (y * matrix[0].y)) + (z * matrix[0].z);
      p->position.y = ((x * matrix[1].x) + (y * matrix[1].y)) + (z * matrix[1].z);
      p->position.z = ((x * matrix[2].x) + (y * matrix[2].y)) + (z * matrix[2].z);
    }
      break;

    case 1:
      switch (p->state)
    {
        f32 temp;
        f32 temp3;
      case 0:
        p->position.x += parent->position.x;
        p->position.y += parent->position.y;
        p->position.z += parent->position.z;
        temp2 = *((f32 *) 0x215A18);
        accel_0 = temp2;
        p->velocity.x = (p->position.x - parent->position.x) * accel_0;
        p->velocity.y = (p->position.y - parent->position.y) * accel_0;
        p->velocity.z = (p->position.z - parent->position.z) * accel_0;
        p->trail = (trail = func_80103878(sizeof(ParticleTrail), 2, 0));
        if (trail != NULL)
      {
        trail->index = 0;
        trail->count = 0;
      }
        p->state++;
        break;

      case 1:
        randomRange = *((f32 *) 0x215A1C);
        jitter = func_8022EBE8(randomRange);
        temp = D_8007DB78.dt;
        accel_1_1 = *((f32 *) 0x215A20);
        p->velocity.x += ((D_80075568.position.x + jitter) - p->position.x) * (temp * accel_1_1);
        jitter = func_8022EBE8(randomRange);
        p->velocity.y += (((D_80075568.position.y + (*((f32 *) 0x215A24))) + jitter) - p->position.y) * (D_8007DB78.dt * accel_1_1);
        jitter = func_8022EBE8(randomRange);
        p->velocity.z += ((D_80075568.position.z + jitter) - p->position.z) * (D_8007DB78.dt * accel_1_1);
        p->position.x += p->velocity.x * D_8007DB78.dt;
        p->position.y += p->velocity.y * D_8007DB78.dt;
        p->position.z += p->velocity.z * D_8007DB78.dt;
        p->remaining -= D_8007DB78.dt;
        if (p->remaining <= 0.0f)
      {
        p->remaining = 0.0f;
      }
        temp3 = D_8007DB78.dt;
        accel_1_2 = *((f32 *) 0x215A28);
        p->velocity.x *= accel_1_2 / temp3;
        p->velocity.y *= accel_1_2 / D_8007DB78.dt;
        p->velocity.z *= accel_1_2 / D_8007DB78.dt;
        if (trail != NULL)
      {
        if ((trail->index--) == 0)
        {
          trail->index = 14;
        }
        trail->points[trail->index] = p->position;
        if (trail->count != 15)
        {
          trail->count++;
        }
      }
        break;

    }

      break;

  }

  if (func_8022EC3C(*((f32 *) 0x215A2C)) > (*((f32 *) 0x215A30)))
  {
    direction.x = -p->velocity.x;
    direction.y = -p->velocity.y;
    direction.z = -p->velocity.z;
    position.x = p->position.x + parent->position.x;
    position.y = p->position.y + parent->position.y;
    position.z = p->position.z + parent->position.z;
    func_8029B6C4(&position, &direction.x);
  }
  position = p->position;
  if (p->state == 0)
  {
    position.x += parent->position.x;
    position.y += parent->position.y;
    scale = *((f32 *) 0x215A34);
    position.z += parent->position.z;
    alphaValue = (parent->remaining / parent->lifetime) * (*((f32 *) 0x215A38));
  }
  else
  {
    f32 fraction;
    fraction = p->remaining / p->lifetime;
    alphaValue = fraction * (*((f32 *) 0x215A3C));
    scale = fraction * (*((f32 *) 0x215A40));
  }
  {
    f32 lim;
    lim = *((f32 *) 0x215A44);
    if (!(lim <= alphaValue))
      firstAlpha = (s32) alphaValue;
    else
      { firstAlpha = (s32) (alphaValue - lim); firstAlpha |= 0x80000000; }
  }
  alpha = firstAlpha;
  {
    f32 mul;
    f32 lim;
    u8 *alphaPtr;
    ParticleColor *end;
    u32 highBit = 0x80000000;
    mul = *((f32 *) 0x215A48);
    lim = *((f32 *) 0x215A4C);
    alphaPtr = (u8 *)&alpha;
    color = colors;
    end = colors + 4;
    loop_0: {
      f32 f;
      u32 t;
      f = (p->remaining / p->lifetime) * mul;
      if (!(lim <= f))
        t = (s32) f;
      else
        t = ((s32) (f - lim)) | highBit;
      color->r = (color->g = (color->b = t));
      color->a = alphaPtr[3];
      color++;
    } if (color < end) { goto loop_0; }
  }
  D_8002C1B0 = func_80296738(0x17);
  if (D_8002C1B0 != NULL)
  {
    func_8021E990(position.x, position.y, position.z, scale, scale, *((f32 *) 0x215A50), colors[0].r, colors[0].g, colors[0].b, colors[0].a, D_8002C1B0);
  }
  if ((trail != NULL) && (trail->count >= 2))
  {
    vertices = func_8021E37C((trail->count - 1) * 4);
    if (vertices != NULL)
    {
      {
        s32 c;
        f64 d;
        f32 f;
        f32 lim;
        do { c = trail->count; } while (0);
        spread = *((f32 *) 0x215A54);
        d = c;
        if (c < 0)
          d += *((f64 *) 0x215A58);
        f = (p->remaining / p->lifetime) * (*((f32 *) 0x215A60));
        spreadStep = inline_fn(spread, (f32) d);
        lim = *((f32 *) 0x215A64);
        if (!(lim <= f))
          secondAlpha = (s32) f;
        else
          { secondAlpha = (s32) (f - lim); secondAlpha |= 0x80000000; }
      }
      alpha = secondAlpha;
      index_1 = trail->index;
      point = (ParticleTrail *) (((u8 *) trail) + (index_1 * (sizeof(ParticleVec))));
      upper.x = (lower.x = point->points[0].x - p->position.x);
      upper.y = (lower.y = point->points[0].y - p->position.y);
      upper.z = (lower.z = point->points[0].z - p->position.z);
      upper.x += spread;
      lower.x -= spread;
      upper.y += spread;
      lower.y -= spread;
      upper.z += spread;
      lower.z -= spread;
      D_8002C1B0 = func_80296738(0x18);
      if (D_8002C1B0 != NULL)
      {
        alphaResult = 0;
        for (i_b = 0; i_b < (trail->count - 1); )
        {
          vertices[alphaResult].x = (s16) upper.x;
          vertices[alphaResult].y = (s16) upper.y;
          vertices[alphaResult].z = (s16) upper.z;
          vertices[alphaResult + 1].x = (s16) lower.x;
          vertices[alphaResult + 1].y = (s16) lower.y;
          vertices[alphaResult + 1].z = (s16) lower.z;
          index_1++;
          if (index_1 == 15)
          {
            index_1 = 0;
          }
          spread += spreadStep;
          lower.x = (upper.x = trail->points[index_1].x - p->position.x);
          lower.y = (upper.y = trail->points[index_1].y - p->position.y);
          lower.z = (upper.z = trail->points[index_1].z - p->position.z);
          lower.x -= spread;
          upper.x += spread;
          lower.y -= spread;
          upper.y += spread;
          lower.z -= spread;
          upper.z += spread;
          vertices[alphaResult + 2].x = (s16) lower.x;
          vertices[alphaResult + 2].y = (s16) lower.y;
          vertices[alphaResult + 2].z = (s16) lower.z;
          i_b++;
          vertices[alphaResult + 3].x = (s16) upper.x;
          vertices[alphaResult + 3].y = (s16) upper.y;
          vertices[alphaResult + 3].z = (s16) upper.z;
          alphaResult += 4;
        }

        {
          u32 quotient;
          f64 stepValue;
          f64 fadeValue;
          quotient = alpha / trail->count;
          stepValue = (s32) quotient;
          if ((s32) quotient < 0)
            stepValue += *(f64 *) 0x215A68;
          fadeStep = (f32) stepValue;
          fadeValue = (s32) alpha;
          if ((s32) alpha < 0)
            fadeValue += *(f64 *) 0x215A70;
          fade = (f32) fadeValue;
        }
        index_2 = 0;
        for (i_b = 0; i_b < alphaResult; i_b += 4)
        {
          u32 rgba;
          rgba = (index_2 & 0xFF) + 0xE3969300u;
          vertices[i_b].flag = 0;
          vertices[i_b].t = 0;
          vertices[i_b].s = 0;
          vertices[i_b].rgba = rgba;
          vertices[i_b + 1].flag = 0;
          vertices[i_b + 1].s = D_8002C1B0->width << 6;
          vertices[i_b + 1].t = 0;
          vertices[i_b + 1].rgba = rgba;
          vertices[i_b + 2].flag = 0;
          vertices[i_b + 2].s = D_8002C1B0->width << 6;
          vertices[i_b + 2].t = D_8002C1B0->height << 6;
          vertices[i_b + 2].rgba = rgba;
          vertices[i_b + 3].flag = 0;
          vertices[i_b + 3].s = 0;
          vertices[i_b + 3].t = D_8002C1B0->height << 6;
          vertices[i_b + 3].rgba = rgba;
          if (!(*(f32 *) 0x215A78 <= fade))
            index_2 = (s32) fade;
          else {
            index_2 = (s32) (fade - *(f32 *) 0x215A78);
            index_2 |= 0x80000000;
          }
          fade -= fadeStep;
        }

        func_80222D10(vertices, alphaResult, 4, D_8002C1B0, p);
      }
    }
  }
}




