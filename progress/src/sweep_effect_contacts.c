typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V6D;
typedef struct 
{
  u8 pad0[0x24];
  f32 radius;
  u8 pad28[0x1C];
  s32 id;
  u8 pad48[0xC];
  V6D pos;
  u8 pad60[0xC];
  V6D vel;
} A6D;
typedef struct 
{
  u8 pad0[0x30];
  u8 flags;
  u8 pad31[0x1F];
} I6D;
typedef struct 
{
  s32 unk0;
  s32 unk4;
  I6D *items;
} L6D;
typedef struct 
{
  u8 pad0[0x12];
  u16 size;
} O6D;
typedef struct 
{
  u8 pad0[0x24];
  V6D pos;
  u8 pad30[0x34];
  O6D *obj;
} C6D;
typedef struct 
{
  u8 pad0[0x24];
  V6D pos;
  u8 pad30[0x10];
} P6D;
typedef struct 
{
  u8 pad0[0x3E];
  s16 count;
  P6D *items;
} G6D;
typedef struct 
{
  u8 type;
  s32 d;
  s32 e;
  V6D pos;
  s32 obj;
  u32 index;
  f32 f;
} E6D;
extern L6D *gCurEffectClass;
extern A6D *gCurEffectOwner;
extern f32 gEffectFrameTimes[];
extern s32 D_800458F0;
extern G6D gCameraMotion;
extern C6D gCamera;
extern u32 gEffectContactCount;
extern E6D gEffectContacts[];
s32 segment_point_within_radius(V6D *, V6D *, f32, V6D *, f32);
/**
 * Sweeps this effect's owner along its velocity (scaled by gEffectFrameTimes[1]) and tests the segment
 * against the camera sphere and each gCameraMotion node sphere (radius from overlay constant
 * 0x2162F4); hits within the camera-motion list are recorded as type-3 entries in gEffectContacts (max
 * 10), with excess hits counted in the dead_count slots. Skipped unless the effect class item has flag
 * bit 1, and unless the class type is 0x1E only when D_800458F0 == 0. If the sweep is degenerate, the
 * end point is nudged by the constant at 0x2162F0.
 */
void sweep_effect_contacts(A6D *arg0)
{
    s16 dead_count_0 = 0;
    s16 dead_count_1 = 0;
    s16 dead_count_2 = 0;
    s16 dead_count_3 = 0;
  V6D sweepStart;
  V6D sweepEnd;
  V6D nodePos;
  A6D *ownerEffect = gCurEffectOwner;
  C6D *camera = &gCamera;
  u32 motionIndex;
  if ((gCurEffectClass->items[arg0->id].flags & 2) && ((gCurEffectClass->unk0 != 0x1E) || (D_800458F0 == 0)))
  {
    { sweepEnd = ownerEffect->pos;
    sweepStart = sweepEnd;
    sweepEnd.x += ownerEffect->vel.x * gEffectFrameTimes[1];
    sweepEnd.y += ownerEffect->vel.y * gEffectFrameTimes[1];
    sweepEnd.z += ownerEffect->vel.z * gEffectFrameTimes[1];
    if (((sweepEnd.x == sweepStart.x) && (sweepEnd.x == sweepStart.y)) && (sweepEnd.z == sweepStart.z))
    {
      sweepEnd.y += *((f32 *) 0x2162F0);
    }
    if (segment_point_within_radius(&sweepStart, &sweepEnd, ownerEffect->radius, &camera->pos, camera->obj->size))
    {
      P6D *motionNode = gCameraMotion.items;
      motionIndex = 0;
      if (gCameraMotion.count != 0)
      {
        f32 motionRadius = *((f32 *) 0x2162F4);
        do
        {
          nodePos.x = motionNode->pos.x;
          nodePos.y = motionNode->pos.y;
          nodePos.z = motionNode->pos.z;
          if (segment_point_within_radius(&sweepStart, &sweepEnd, ownerEffect->radius, &nodePos, motionRadius))
          {
            if (gEffectContactCount < 10)
            {
              { gEffectContacts[gEffectContactCount].type = 3; }
              gEffectContacts[gEffectContactCount].pos = sweepEnd;
              gEffectContacts[gEffectContactCount].index = motionIndex;
              gEffectContactCount++;
            } else {
                dead_count_0++;
            }
          }
          motionIndex++;
          motionNode++;
        }
        while (motionIndex < gCameraMotion.count);
      }
    }        dead_count_1++;
        dead_count_2++;
        dead_count_3++;
 }
  }
}
