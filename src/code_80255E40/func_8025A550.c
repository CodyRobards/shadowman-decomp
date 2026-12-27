#include "common_code_80255E40.h"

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
extern void *D_8002C1B0;
extern u8 D_80036B9C[];
extern VecA550 D_8002E04C[];
extern void *D_80072C50[];
extern VecA550 D_80072C70[];
extern s32 D_80074BB0;
extern s32 D_80074BF4;
extern u8 D_8007DB98;
void *func_80109918(s32, s32, u16);
u32 func_80113AD0(void);
void func_8022E848(VecA550 *, VecA550 *, f32, s32, s32, s32, s32, u8 *);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_8025B6C0(void);
void func_802A1140(VecA550 *, VecA550 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);

void func_8025A550(ObjectA550 *obj)
{
  ActorA550 *actor;
  if (D_8007DB98 != 0)
  {
    return;
  }
  func_8025B6C0();
  if (!(D_80074BF4 & 2))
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
      D_8002C1B0 = D_80036B9C;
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
      func_8022E848(&lower, &upper, 8.0f, 0, 60, 2, 0, colors);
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
      if ((D_80074BB0 == 3) || (D_80074BB0 == 0x13))
      {
        reverse = 1;
      }
      upper = actor->pos;
      upper.y += 400.0f;
      D_8002C1B0 = D_80036B9C;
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
      func_8022E848(&lower, &upper, 8.0f, 0, 60, 2, 0, colors);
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
        point.x = actor->pos.x + D_8002E04C[i].x;
        point.y = actor->pos.y + D_8002E04C[i].y;
        if (reverse)
        {
          point.z = actor->pos.z - D_8002E04C[i].z;
        }
        else
        {
          point.z = actor->pos.z + D_8002E04C[i].z;
        }
        if (D_80072C50[i] == NULL)
        {
          D_80072C70[i] = point;
          D_80072C50[i] = func_80109918((s32) &D_80072C70[i], 0x7F, 0xE8);
        }
        D_8002C1B0 = D_80036B9C;
        func_8022E848(&actor->pos, &point, func_8022EBE8(1.5f) + 6.0f, 0, 60, 2, 0, colors);
        velocity.x = func_8022EBE8(1.0f);
        velocity.y = func_8022EC3C(0.2f);
        velocity.z = func_8022EBE8(1.0f);
        func_802A1140(&point, &velocity, 0.96f, func_8022EC3C(2.0f) + 4.0f, func_8022EC3C(10.0f) + 30.0f, 0x1C, (f32) (((s32) func_80113AD0()) % 3), 200, 0, 255, 0);
      }
      break;
    }

  }
}
