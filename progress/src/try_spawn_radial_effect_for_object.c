typedef struct { u8 pad00[0x44]; s32 flags; u8 pad48[0x38]; f32 field80; } RadialBurstActorInfo;
typedef struct { EffectVec position; u8 pad0C[0x60]; RadialBurstActorInfo *actorInfo; } RadialBurstObject;
typedef struct { u8 pad00[0x98]; void *objectNode; } RadialBurstEffectOwner;
typedef struct { u8 pad00[0xC]; RadialBurstEffectOwner *ownerInfo; } RadialBurstEffectNode;
f32 random_offset(f32);
s32 trace_line_of_sight(EffectVec *, EffectVec *, f32, s32);
RadialBurstEffectNode *spawn_effect_at(EffectVec *, EffectVec *, u8 *, s32, s32, s32);
extern u8 D_00217A0C[];
extern s32 gTraceMode;
extern RadialBurstActorInfo *gActor;
extern EffectCopySource *gRadialBurstOrigin;
extern u32 gRadialBurstSpawnCount;

/**
 * Per-object callback run by spawn_radial_effect_burst (via for_each_object)
 * while it builds a ring of up to five effects around the burst origin.
 * Makes the current actor this object's info, and if it has flag
 * 0x08000000 set and field80 is below the ROM threshold, traces line of
 * sight from the burst origin (raised by the ROM height constant) to this
 * object. When the trace is clear, spawns one radial effect at the origin
 * with a random sideways velocity and that height for its rise, records
 * this object node as the spawned effect's owner, and counts the spawn.
 * The *(f32 *)0x2166B0/B4/B8 reads are genuine ROM constants (threshold,
 * rise height, random range) kept as absolute addresses for the match.
 */
void try_spawn_radial_effect_for_object(void *objectNode, RadialBurstObject *object) {
    EffectVec velocity;
    EffectVec traceStart;
    EffectVec traceEnd;
    RadialBurstEffectNode *spawnedEffect;
    f32 riseHeight;
    f32 randomRange;

    if (gRadialBurstSpawnCount < 5) {
        gActor = object->actorInfo;
        if ((gActor->flags & 0x08000000) && gActor->field80 < *(f32 *)0x2166B0) {
            riseHeight = *(f32 *)0x2166B4;
            traceStart = gRadialBurstOrigin->position;
            traceStart.y += riseHeight;
            gTraceMode = 3;
            traceEnd = object->position;
            if (trace_line_of_sight(&traceStart, &traceEnd, 1.0f, 3) == 0) {
                randomRange = *(f32 *)0x2166B8;
                velocity.x = random_offset(randomRange);
                velocity.z = random_offset(randomRange);
                velocity.y = riseHeight;
                spawnedEffect = spawn_effect_at(&gRadialBurstOrigin->position, &velocity, D_00217A0C, 0, 0, 0);
                if (spawnedEffect != NULL) {
                    if (spawnedEffect->ownerInfo != NULL) {
                        spawnedEffect->ownerInfo->objectNode = objectNode;
                    }
                    gRadialBurstSpawnCount++;
                }
            }
        }
    }
}
