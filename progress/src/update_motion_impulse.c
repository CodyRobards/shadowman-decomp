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

typedef struct {
    u8 pad00[0x10];
    EffectVec currentPosition;
} MotionImpulseState;

typedef struct {
    u8 pad00[0x24];
    EffectVec position;
    u8 pad30[0x3C];
    MotionImpulseState *behaviourState;
} MotionImpulseActor;

typedef struct {
    u8 pad00[8];
    MotionImpulseActor *actor;
} MotionImpulseEntry;

extern f32 gMotionImpulse[3];

/**
 * Displacement since the behaviour state last captured the actor's
 * position: writes actor position minus the state's currentPosition
 * (+0x10) into the gMotionImpulse vector, the per-frame motion amount
 * other motion/camera code consumes. Called through a dispatch table
 * (no direct callers); the +0x6C state layout matches the neighbouring
 * update_sliding_actor.
 */
void update_motion_impulse(MotionImpulseEntry *entry) {
    MotionImpulseActor *actor;
    MotionImpulseState *state;

    actor = entry->actor;
    state = actor->behaviourState;
    gMotionImpulse[0] = actor->position.x - state->currentPosition.x;
    gMotionImpulse[1] = actor->position.y - state->currentPosition.y;
    gMotionImpulse[2] = actor->position.z - state->currentPosition.z;
}
