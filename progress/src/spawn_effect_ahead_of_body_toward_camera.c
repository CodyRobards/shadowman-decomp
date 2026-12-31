typedef struct { u8 pad00[0x1C]; f32 yaw; u8 pad20[4]; EffectVec position; u8 pad30[4]; u8 matrix[4]; } ActorBodyForEffect;
typedef struct { u8 pad00[0xC]; EffectVec velocity; u8 pad18[0xC]; EffectVec position; } CameraForEffect;
typedef struct { u8 pad00[0x40]; u8 effectId; u8 pad41[0x57]; u16 effectVariant; } ActorForEffect;
extern ActorBodyForEffect *gBody;
extern CameraForEffect gCamera;
extern ActorForEffect *gActor;
extern u8 gTargetEffectSpawnDef[];
extern u8 D_217C4C[];
void transform_vector(f32, f32, f32, EffectVec *, void *);
void spawn_effect_at(EffectVec *, EffectVec *, void *, s32, s32, s32);

/**
 * Spawn an effect ahead of the current actor's body, aimed at the camera.
 *
 * The spawn position is the body position plus the body's own matrix
 * applied to (0, 0, 250). The direction runs from the body (raised by the
 * height offset constant at 0x215418) to the camera position, led by the
 * camera velocity scaled by the constant at 0x21541C. Which spawn
 * definition is used is chosen by the current actor's effectVariant
 * (+0x98); the entry within it is selected by effectId (+0x40).
 *
 * Quirk preserved from the original: localOffset.y (yaw minus the height
 * offset) is stored but the transform is called with localOffset.x for
 * both of its first two arguments.
 */
void spawn_effect_ahead_of_body_toward_camera(void) {
    EffectVec spawnPosition;
    EffectVec localOffset;
    EffectVec effectDirection;
    f32 heightOffset = *(f32 *)0x215418;
    f32 cameraLead;
    f32 zeroX;

    localOffset.x = 0.0f;
    localOffset.y = gBody->yaw - heightOffset;
    localOffset.z = 0.0f;
    zeroX = localOffset.x;
    transform_vector(zeroX, zeroX, 250.0f, &spawnPosition, gBody->matrix);
    spawnPosition.x += gBody->position.x;
    spawnPosition.y += gBody->position.y;
    spawnPosition.z += gBody->position.z;
    cameraLead = *(f32 *)0x21541C;
    effectDirection.x = gCamera.position.x - gBody->position.x;
    effectDirection.y = gCamera.position.y - (gBody->position.y + heightOffset);
    effectDirection.z = gCamera.position.z - gBody->position.z;
    effectDirection.x += gCamera.velocity.x * cameraLead;
    effectDirection.y += gCamera.velocity.y * cameraLead;
    effectDirection.z += gCamera.velocity.z * cameraLead;
    if (gActor->effectVariant == 0) {
        spawn_effect_at(&spawnPosition, &effectDirection, gTargetEffectSpawnDef, 0, 1, gActor->effectId);
    } else {
        spawn_effect_at(&spawnPosition, &effectDirection, D_217C4C, 0, 1, gActor->effectId);
    }
}
