/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK finish_expired_effect(EffectTickOwner *);
M2C_UNK update_effect(EffectTickOwner *);
extern f32 gEffectFrameTimes[];

/**
 * Advances one spawned effect owner by one frame.
 *
 * Runs the owner's contact/movement update, then applies gravity to
 * velocity.y when the owner's current state has moveFlags bit 0 set.
 * Counts lifeRemaining down by the frame delta (gEffectFrameTimes[1]),
 * clamps it at zero, and finishes the effect once it has expired.
 */
void tick_effect_owner(EffectTickOwner *owner) {
    f32 remaining;

    update_effect(owner);
    if (owner->type->states[owner->state].moveFlags & 1) {
        owner->velocity.y = (f32) (owner->velocity.y - (gEffectFrameTimes[1] * *(f32 *)0x21695C));
    }
    remaining = owner->lifeRemaining - gEffectFrameTimes[1];
    owner->lifeRemaining = remaining;
    if (remaining <= 0.0f) {
        owner->lifeRemaining = 0.0f;
    }
    if (owner->lifeRemaining <= 0.0f) {
        finish_expired_effect(owner);
    }
}
