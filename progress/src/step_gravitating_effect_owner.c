/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK point_in_trigger_volume(f32, f32, s32);       /* extern */
M2C_UNK finish_expired_effect(void *);                      /* extern */
M2C_UNK update_effect();                            /* extern */
extern M2C_UNK gEffectFrameTimes;

/**
 * Steps one effect owner for a frame: runs its contact update, applies
 * gravity to its fall velocity when the current state's move flag asks
 * for it, and probes the trigger volume at its position. It then ticks
 * the effect's lifetime down by the frame delta, clamps it at zero, and
 * finishes the effect once the lifetime has expired.
 */
void step_gravitating_effect_owner(EffectActor *effect) {
    f32 remainingLifetime;
    EffectActorClass *effectClass;

    update_effect();
    effectClass = effect->type;
    if (effectClass->states[effect->state].moveFlags & 1) {
        effect->velocity.y = (f32) (effect->velocity.y - (*(f32 *)((s8 *)&gEffectFrameTimes + 4) * *(f32 *)0x21631C));
    }
    point_in_trigger_volume(effect->position.x, effect->position.y, *(s32 *)&effect->position.z);
    remainingLifetime = effect->lifetime - *(f32 *)((s8 *)&gEffectFrameTimes + 4);
    effect->lifetime = remainingLifetime;
    if (remainingLifetime <= 0.0f) {
        effect->lifetime = 0.0f;
    }
    if (effect->lifetime <= 0.0f) {
        finish_expired_effect(effect);
    }
}
