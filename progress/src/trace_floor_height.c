typedef struct { f32 x, y, z; } Vec3Floor;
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
extern void copy_body_position_to_actor(void);

/**
 * Traces the current actor's body straight down to the floor: on a hit it
 * records the struck surface and triangle kind on the actor, sets the body
 * height to the hit height minus the actor type's offset, and copies the
 * body position back to the actor. On a miss it clears the surface and
 * returns the default floor height. Returns the resulting body Y.
 */
f32 trace_floor_height(Vec3Floor desiredPos) {
    Vec3Floor traceStart;
    Vec3Floor traceEnd;
    f32 groundY;
    traceStart = gBody->pos;
    traceStart.y += gWeaponInfo[gActor->type].traceStartHeightAdd;
    traceEnd.x = traceStart.x;
    traceEnd.y = desiredPos.y - *(f32 *)0x214138;
    traceEnd.z = traceStart.z;
    trace_collision(&traceStart, &traceEnd, 1.0f);
    if (gSweepState.hit != 0) {
        s32 actorType = gActor->type;
        f32 hitY = gSweepState.y;
        gActor->surf = gSweepState.mesh->base + gSweepState.tri->idx * 16;
        gActor->floorY = gSweepState.y;
        groundY = hitY - gWeaponInfo[actorType].hitHeightSubtract;
        gActor->kind = gSweepState.tri->kind;
        gBody->pos.y = groundY;
        copy_body_position_to_actor();
    } else {
        gActor->surf = 0;
        groundY = *(f32 *)0x21413C;
        gActor->floorY = groundY;
    }
    return groundY;
}
