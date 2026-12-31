typedef struct {
    f32 x, y, z;
} EffectRotationVec;

/* Effect-copy record: rotation vec3 at +0x84, rotation-step vec3 at
 * +0x90 (the layout update_fading_effect and
 * update_effect_copy_lifetime use). */
typedef struct {
    u8 pad00[0x84];
    EffectRotationVec rotation;
    EffectRotationVec rotationStep;
} AdvanceEffectRotationRecord;

/**
 * Advances an effect record's rotation (+0x84) by its per-frame
 * rotation step (+0x90), component by component. The unscaled sibling
 * of advance_effect_position_by_direction, called through the same
 * effect callback table (this is the rotation advance
 * update_fading_effect performs inline in its state 0).
 */
void advance_effect_rotation_by_step(AdvanceEffectRotationRecord *effect) {
    effect->rotation.x += effect->rotationStep.x;
    effect->rotation.y += effect->rotationStep.y;
    effect->rotation.z += effect->rotationStep.z;
}
