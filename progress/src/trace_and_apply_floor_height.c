typedef struct { f32 x; f32 y; f32 z; } Vec3Floor;
typedef struct { u8 pad0[0x24]; Vec3Floor pos; } BodyWithPos;
typedef struct { u8 pad0[0x40]; u8 type; u8 pad41[0x97]; f32 floorY; s32 surf; s16 kind; } CurrentActorFloor;
typedef struct { u8 pad0[0x30]; f32 hitHeightSubtract; u8 pad34[4]; f32 traceStartHeightAdd; u8 pad3C[0x30]; } ActorTypeFloorInfo;
typedef struct { u8 pad0[2]; u8 kind; u8 pad3[5]; u16 idx; } HitTriangleFloor;
typedef struct { u8 pad0[0x1C]; s32 base; } HitMeshFloor;
typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[8]; f32 y; u8 pad88[4]; HitMeshFloor *mesh; HitTriangleFloor *tri; } SweepHitStateFloor;
extern BodyWithPos *gBody;
extern CurrentActorFloor *gActor;
extern ActorTypeFloorInfo gWeaponInfo[];
extern SweepHitStateFloor gSweepState;
extern void trace_collision(Vec3Floor *, Vec3Floor *, f32);
inline static f32 sweep_hit_y(void)
{
  return gSweepState.y;
}

/**
 * Traces collision straight down from the body position (raised by the
 * actor type's traceStartHeightAdd) toward desiredPos.y minus a ROM
 * constant, with radius 1.0f. On a hit it records the struck surface
 * (mesh base plus triangle index * 16), the hit height and the triangle
 * kind on the actor, and sets the body Y to the hit height minus the
 * actor type's hitHeightSubtract. On a miss it clears the surface and
 * sets the actor's floorY to a ROM default height, leaving the body Y
 * unchanged. Unlike trace_floor_height it returns nothing and does not
 * copy the body position back to the actor.
 */
void trace_and_apply_floor_height(Vec3Floor desiredPos)
{
  Vec3Floor traceStart;
  Vec3Floor traceEnd;
  traceStart = gBody->pos;
  traceStart.y += gWeaponInfo[gActor->type].traceStartHeightAdd;
  traceEnd.x = traceStart.x;
  traceEnd.y = desiredPos.y - (*((f32 *) 0x2155F4));
  traceEnd.z = traceStart.z;
  trace_collision(&traceStart, &traceEnd, 1.0f);
  if (gSweepState.hit != 0)
  {
    f32 groundY;
    HitTriangleFloor *tri = gSweepState.tri;
    CurrentActorFloor *actor = gActor;
    u16 index = tri->idx;
    HitMeshFloor *mesh = gSweepState.mesh;
    f32 hitY = sweep_hit_y();
    actor->surf = mesh->base + (index * 16);
    actor->floorY = sweep_hit_y();
    groundY = gWeaponInfo[actor->type].hitHeightSubtract;
    groundY = hitY - groundY;
    actor->kind = gSweepState.tri->kind;
    gBody->pos.y = groundY;
  }
  else
  {
    gActor->surf = 0;
    gActor->floorY = *((f32 *) 0x2155F8);
  }
}
