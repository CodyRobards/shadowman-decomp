extern EffectClock gEffectState;

/**
 * Move an effect record's position along its direction by this frame's
 * timestep: position += direction * gEffectState.delta, per component.
 */
void advance_effect_position_by_direction(EffectCopySource *effect) {
    effect->position.x = effect->position.x + (effect->direction.x * gEffectState.delta);
    effect->position.y = effect->position.y + (effect->direction.y * gEffectState.delta);
    effect->position.z = effect->position.z + (effect->direction.z * gEffectState.delta);
}
