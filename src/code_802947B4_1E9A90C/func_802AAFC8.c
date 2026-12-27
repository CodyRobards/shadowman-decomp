#include "common.h"

typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} TrailVec;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  f32 w;
} TrailQuat;
typedef struct 
{
  u8 pad_00[0x33];
  u8 flags;
  u8 pad_34[0x1C];
} TrailEntry;
typedef struct { u32 unk_00; TrailVec *target; u32 unk_08; TrailVec points[5][10]; u32 counts[5]; } TrailHistory;
typedef struct TrailObject TrailObject;
typedef struct 
{
  u8 pad_00[8];
  TrailEntry *entries;
  u8 pad_0C[0xC];
  void (*onExpire)(TrailObject *);
} TrailDefinition;
typedef struct 
{
  u32 unk_00;
  TrailVec *target;
} TrailHistoryHeader;
struct TrailObject
{
  u8 pad_00[8];
  TrailDefinition *definition;
  TrailHistory *history;
  u8 pad_10[0x20];
  f32 lifetime;
  u8 pad_34[0x10];
  s32 entry;
  u8 pad_48[6];
  u16 arrived;
  u8 flags;
  s8 mode;
  u8 pad_52[2];
  TrailVec position;
  TrailVec target;
  TrailVec velocity;
};
typedef struct 
{
  u8 pad_00[0x14];
  f32 step;
} TrailTime;
extern TrailTime D_8007DB78;
f32 func_8022EBE8(f32);
f32 func_8025D960(TrailVec *);
void func_8023FA1C(TrailVec *, TrailVec *, TrailQuat *);
void func_8023F818(TrailQuat *, f32);
void func_8023F58C(void *, void *, void *);
void func_802A6808(TrailObject *);
void func_802AAFC8(TrailObject *object)
{
  u32 trail = 0;
  TrailDefinition *definition = object->definition;
  TrailHistory *history = object->history;
  TrailHistory *base = history;
  TrailVec delta;
  TrailVec direction;
  TrailQuat rotation;
  do
  {
    if (base != NULL)
    {
      s32 i = 9;
do {base->points[trail][i].x = base->points[trail][i-1].x + func_8022EBE8(8.0f);
base->points[trail][i].y = base->points[trail][i-1].y + func_8022EBE8(8.0f);
base->points[trail][i].z = base->points[trail][i-1].z + func_8022EBE8(8.0f);
 i--; } while (i != 0);
      base->points[trail][0] = object->position;
      if ((++base->counts[trail]) > 10U)
      {
        base->counts[trail] = 10;
      }
    }
    trail++;
  }
  while (trail < 5U);
  if (!(object->flags & 4))
  {
    func_802A6808(object);
    if (object->definition->entries[object->entry].flags & 1)
    {
      object->velocity.y -= D_8007DB78.step * 0.9f;
    }
  }
  else
    if (object->mode == 0)
  {
    object->position.x += object->velocity.x * D_8007DB78.step;
    object->position.y += object->velocity.y * D_8007DB78.step;
    object->position.z += object->velocity.z * D_8007DB78.step;
    delta.x = object->target.x - object->position.x;
    delta.y = object->target.y - object->position.y;
    delta.z = object->target.z - object->position.z;
    if (50.0f < func_8025D960(&delta))
    {
      if (object->arrived == 0)
      {
        direction = object->velocity;
        func_8025D960(&direction);
        func_8023FA1C(&direction, &delta, &rotation);
        func_8023F818(&rotation, 0.97814f);
        func_8023F58C(&rotation, &direction, &object->velocity);
        object->velocity.x *= 12.0f;
        object->velocity.y *= 12.0f;
        object->velocity.z *= 12.0f;
      }
    }
    else
      if (object->arrived == 0)
    {
      object->arrived++;
    }
  }
  else
    if ((object->mode == 1) && (history != NULL))
  {
    if (history->target != NULL)
    {
      object->target = *history->target;
    }
    object->position.x += object->velocity.x * D_8007DB78.step;
    object->position.y += object->velocity.y * D_8007DB78.step;
    object->position.z += object->velocity.z * D_8007DB78.step;
    delta.x = object->target.x - object->position.x;
    delta.y = object->target.y - object->position.y;
    delta.z = object->target.z - object->position.z;
    if (100.0f < func_8025D960(&delta))
    {
      direction = object->velocity;
      func_8025D960(&direction);
      func_8023FA1C(&direction, &delta, &rotation);
      func_8023F818(&rotation, 0.97814f);
      func_8023F58C(&rotation, &direction, &object->velocity);
      object->velocity.x *= 15.0f;
      object->velocity.y *= 15.0f;
      object->velocity.z *= 15.0f;
    }
  }
  object->lifetime = object->lifetime - D_8007DB78.step;
  if (object->lifetime <= 0.0f)
  {
    object->lifetime = 0.0f;
  }
  if ((object->lifetime <= 0.0f) && (definition->onExpire != NULL))
  {
    definition->onExpire(object);
  }
}
