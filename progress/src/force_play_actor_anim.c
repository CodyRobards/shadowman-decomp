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

typedef struct MotionState {
    u8 pad00[4];
    s16 currentMotionId;
    u8 pad06[0x16];
    u16 slot2Word;
} MotionState;
typedef struct Actor {
    u8 pad00[0x40];
    u8 actorIndex;
    u8 pad41[3];
    s32 flags;
    s32 flags2;
    u8 pad4C[9];
    s8 unk55;
    s8 animState;
    u8 pad57[0xB1];
    s32 soundHandle;
    MotionState *motionState;
} Actor;

extern void *gBody;
extern Actor *gActor;
void start_motion(void *, void *, s32, s32, s32, s32);
s32 stop_sound(s32);

/**
 * Force-start animation animId on the current actor: start_motion runs it
 * in slot 2 at frame 0xA (animArg passed through), then bit 1 of the
 * slot-2 motion word is cleared. Unless the actor index is 0x20 or 0x23,
 * the actor's current sound handle (+0x108) is stopped and cleared.
 * Always returns 1.
 */
s32 force_play_actor_anim(s32 animId, s32 animArg) {
    MotionState *motionState;
    start_motion(gBody, gActor->motionState, animId, 0xA, animArg, 2);
    motionState = gActor->motionState;
    motionState->slot2Word = (u16)(motionState->slot2Word & 0xFFFD);
    switch (gActor->actorIndex) {
    case 0x20:
    case 0x23:
        return 1;
    }
    if (gActor->soundHandle != 0) {
        stop_sound(gActor->soundHandle);
        gActor->soundHandle = 0;
    }
    return 1;
}
