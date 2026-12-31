typedef struct { u8 pad00[0x1C]; f32 yaw; u8 pad20[4]; EffectVec position; u8 pad30[4]; u8 matrix[4]; } EffectAheadBody;
typedef struct { u8 pad00[0x24]; EffectVec position; } EffectAheadCamera;
typedef struct { u8 pad00[0x40]; u8 effectId; } EffectAheadActor;
extern EffectAheadBody *gBody;
extern EffectAheadCamera gCamera;
extern EffectAheadActor *gActor;
extern u8 D_217C2C[];
void transform_vector(f32, f32, f32, EffectVec *, void *);
void spawn_effect_at(EffectVec *, EffectVec *, void *, s32, s32, s32);

/**
 * Spawn a fixed effect definition ahead of the current actor's body,
 * aimed at the camera.
 *
 * The spawn position is the body position plus the body's own matrix
 * applied to (0, 0, 250). The direction runs from the body (lowered by
 * the height-offset constant at 0x215420) to the camera position. The
 * entry within the fixed definition D_217C2C is selected by the current
 * actor's effectId (+0x40).
 *
 * Quirk preserved from the original: localOffset.y (yaw minus the
 * height offset) is stored but the transform is called with
 * localOffset.x for both of its first two arguments.
 */
void spawn_fixed_effect_ahead_of_body_toward_camera(void) {
    EffectVec spawnPosition;
    EffectVec localOffset;
    EffectVec effectDirection;
    f32 heightOffset = *(f32 *)0x215420;
    f32 zeroX;

    localOffset.x = 0.0f;
    localOffset.y = gBody->yaw - heightOffset;
    localOffset.z = 0.0f;
    zeroX = localOffset.x;
    transform_vector(zeroX, zeroX, 250.0f, &spawnPosition, gBody->matrix);
    spawnPosition.x += gBody->position.x;
    spawnPosition.y += gBody->position.y;
    spawnPosition.z += gBody->position.z;
    effectDirection.x = gCamera.position.x - gBody->position.x;
    effectDirection.y = gCamera.position.y - (gBody->position.y - heightOffset);
    effectDirection.z = gCamera.position.z - gBody->position.z;
    spawn_effect_at(&spawnPosition, &effectDirection, D_217C2C, 0, 1, gActor->effectId);
}
