typedef struct { f32 x, y, z; } Vec3fGroundHeight;
typedef struct { char pad0[0x3E]; u8 probeRadius; char pad3F; u8 bodyType; char pad41[7]; s32 flags; char pad4C[0x40]; f32 groundNormalY; } GroundActor;
typedef struct { f32 x, y, z, w; } SweepSurfaceVec;
typedef struct { char pad0[0x1C]; SweepSurfaceVec *surfaceVecs; } SweepHitSurface;
typedef struct { char pad0[8]; u16 surfaceIndex; } SweepHitPart;
typedef struct { char pad0[0x78]; s32 hitType; f32 dist; f32 pos[3]; SweepHitSurface *hitSurface; SweepHitPart *hitPart; s32 unk94; s32 unk98; } SweepResult;
typedef struct { char pad0[0x30]; f32 heightOffset; char pad34[0x38]; } BodyTypeInfo;
typedef struct { char pad0[0x28]; f32 groundHeight; } BodyInfo;
void normalize_vec(f32 *);
void run_trace_sweep_with_mode(f32 *, f32 *, s32, s32);
extern BodyTypeInfo gWeaponInfo[];
extern BodyInfo *gBody;
extern SweepResult gSweepState;
extern f32 gStepHeight;
extern GroundActor *gActor;

/**
 * Probe for the ground under a point ahead of the actor: normalise the
 * horizontal move direction, scale it by the actor's probe radius, and
 * sweep down from a step-height above the actor. On a type-1 hit it
 * records the surface normal's y component and returns the hit height
 * minus the body type's height offset; otherwise it returns the body's
 * fallback ground height minus a constant. Choice of sweep mode (7 vs 3)
 * depends on bit 0x40000 of the actor's flags.
 */
f32 find_ground_height(Vec3fGroundHeight pos, f32 moveDirX, f32 moveDirZ)
{
    f32 probeStart[3];
    f32 probeEnd[3];
    SweepResult *sweep;

    probeStart[0] = moveDirX;
    probeStart[1] = 0.0f;
    probeStart[2] = moveDirZ;
    normalize_vec(probeStart);
    probeStart[0] *= gActor->probeRadius;
    probeStart[2] *= gActor->probeRadius;
    probeStart[0] += pos.x;
    probeStart[1] += pos.y + gStepHeight;
    probeStart[2] += pos.z;
    probeEnd[0] = probeStart[0];
    probeEnd[1] = pos.y - *(f32 *)0x21412C;
    probeEnd[2] = probeStart[2];
    if (gActor->flags & 0x40000) {
        run_trace_sweep_with_mode(probeStart, probeEnd, 0x40A00000, 7);
    } else {
        run_trace_sweep_with_mode(probeStart, probeEnd, 0x40A00000, 3);
    }
    gActor->groundNormalY = *(f32 *)0x214130;
    sweep = &gSweepState;
    if (sweep->hitType == 1 && sweep->unk98 == 0) {
        gActor->groundNormalY = -sweep->hitSurface->surfaceVecs[sweep->hitPart->surfaceIndex].y;
        return sweep->pos[1] - gWeaponInfo[gActor->bodyType].heightOffset;
    }
    return gBody->groundHeight - *(f32 *)0x214134;
}
