typedef struct { f32 x; f32 y; f32 z; } Vec3EC00;
typedef struct { u8 pad0[0x24]; Vec3EC00 pos; } BodyEC00;
typedef struct { u8 pad0[0x40]; u8 type; } ActorEC00;
typedef struct { u8 pad0[0x30]; f32 hitHeightSubtract; u8 pad34[4]; f32 traceStartHeightAdd; u8 pad3C[0x30]; } WeaponInfoEC00;
typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[8]; f32 y; } SweepStateEC00;
extern BodyEC00 *gBody;
extern ActorEC00 *gActor;
extern WeaponInfoEC00 gWeaponInfo[];
extern SweepStateEC00 gSweepState;
extern void trace_collision(Vec3EC00 *, Vec3EC00 *, f32);

/**
 * Traces collision straight down from the body position (raised by the
 * actor type's traceStartHeightAdd) toward the body Y minus a ROM constant,
 * with radius 1.0f. On a sweep hit, if the body Y is below the hit height
 * minus the type's hitHeightSubtract, it raises the body Y to that height
 * and returns 1. Returns 0 on a miss or when the body is already at or
 * above that height. Unlike trace_and_apply_floor_height it takes no
 * desired position and records nothing on the actor.
 */
s32 raise_body_to_floor_height(void)
{
  Vec3EC00 traceStart;
  Vec3EC00 traceEnd;
  traceStart = gBody->pos;
  traceStart.y += gWeaponInfo[gActor->type].traceStartHeightAdd;
  traceEnd.x = traceStart.x;
  traceEnd.y = gBody->pos.y - (*((f32 *) 0x214858));
  traceEnd.z = traceStart.z;
  trace_collision(&traceStart, &traceEnd, 1.0f);
  if (gSweepState.hit != 0)
  {
    f32 groundY;
    groundY = gSweepState.y - gWeaponInfo[gActor->type].hitHeightSubtract;
    if (gBody->pos.y < groundY)
    {
      gBody->pos.y = groundY;
      return 1;
    }
    return 0;
  }
  return 0;
}
