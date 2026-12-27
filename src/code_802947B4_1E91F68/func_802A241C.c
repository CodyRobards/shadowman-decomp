#include "common.h"

typedef struct { f32 x, y, z; } Vec_2A241C;
typedef struct { u8 pad0[0x54]; f32 unk54; f32 unk58; } Part_2A241C;
typedef struct { s32 kind; s32 state; u8 pad8[0x10]; f32 amount; } Fx_2A241C;
s32 func_80113AD0(void);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_8023E724(void *, u32, void *, Vec_2A241C *);
Part_2A241C *func_802978E4(Vec_2A241C *, Vec_2A241C *, s32);
void func_80299D50(s32, Vec_2A241C *, Vec_2A241C *, f32, f32, s32);
void func_8029B14C(Vec_2A241C *, Vec_2A241C *, f32, f32, s32);
extern u8 D_80036B1C[];
extern u32 D_80036B2C[];
extern s32 D_8005E6E8[];
extern u8 D_80075518[];
extern s16 D_80075556;
extern Fx_2A241C D_8007BAB8;
extern s32 D_8007BABC;
extern f32 D_8007BAD0;
extern f32 D_8007DB8C;

void func_802A241C(void)
{
  Vec_2A241C offset;
  Vec_2A241C origin;
  Vec_2A241C velocity;
  u32 count;
  u32 i;
  s32 effect;
  f32 x;
  Part_2A241C *part;

  switch (D_8007BABC)
  {
    case 3:
    case 9:
      count = D_8007BAD0 * 0.22f;
      for (i = 0; i < count; i++)
      {
        func_8023E724(D_80075518, D_80036B2C[i], D_80036B1C, &origin);
        offset = origin;
        offset.x += func_8022EBE8(15.0f);
        offset.y += func_8022EBE8(15.0f);
        offset.z += func_8022EBE8(15.0f);
        velocity.x = velocity.z = 0.0f;
        velocity.y = func_8022EC3C(2.0f) + 0.5f;
        if (func_80113AD0() % 10 >= 5)
        {
          func_8029B14C(&origin, &velocity, 0.9f, 15.0f, 2);
        }
        else
        {
          effect = 0xF;
          if (D_8007BAB8.kind == 1) effect = 0x2C;
          x = func_8022EC3C(4.0f) + 0.2f;
          func_80299D50(effect, &origin, &velocity, x, func_8022EC3C(0.6f) + 0.2f, 1);
        }
        if (func_80113AD0() % 10 >= 9)
        {
          if (D_8007BAB8.kind == 1)
          {
            x = func_8022EC3C(8.0f) + 1.4f;
            func_80299D50(0x2B, &origin, &velocity, x, func_8022EC3C(0.4f) + 0.1f, 1);
          }
          else
          {
            x = func_8022EC3C(8.0f) + 1.4f;
            func_80299D50(3, &origin, &velocity, x, func_8022EC3C(0.4f) + 0.1f, 1);
          }
        }
      }
      break;
    case 0xA:
      count = D_80075556;
      for (i = 0; i < count; i++)
      {
        if (func_8022EC3C(10.0f) > 9.0f)
        {
          func_8023E724(D_80075518, i, D_80036B1C, &origin);
          offset = origin;
          offset.x += func_8022EBE8(15.0f);
          offset.y += func_8022EBE8(15.0f);
          offset.z += func_8022EBE8(15.0f);
          velocity.x = velocity.z = 0.0f;
          velocity.y = func_8022EC3C(2.0f) + 0.5f;
          part = func_802978E4(&origin, &velocity, D_8005E6E8[0]);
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
  if (D_8007BAB8.amount < 100.0f) D_8007BAB8.amount += D_8007DB8C;
  if (D_8007BAB8.amount > 100.0f) D_8007BAB8.amount = 100.0f;
}
