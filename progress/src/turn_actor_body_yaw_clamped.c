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

M2C_UNK turn_body_yaw_scaled(f32);                         /* extern */
extern void *gActor;

/**
 * Unless actorObj's flag at +0x138 is set, turns the body yaw by a clamped amount: the requested turn
 * is actorObj's yaw delta at +0x1C times the constant at 0x001020D8 times byte 0 of the turn-table
 * entry indexed by the current animation id (the s16 at +4 of the animation pointed to by
 * gActor+0x10C, entries are 4 bytes into turnTable). The result is clamped to +/- byte 1 of that
 * entry, then passed to turn_body_yaw_scaled.
 */
void turn_actor_body_yaw_clamped(void *actorObj, s32 turnTable) {
    f32 requestedTurn;
    f32 clampBound;
    u8 turnLimit;
    void *turnEntry;

    if (M2C_FIELD(actorObj, u8 *, 0x138) == 0) {
        turnEntry = turnTable + (M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s16 *, 4) * 4);
        requestedTurn = M2C_FIELD(actorObj, f32 *, 0x1C) * *(f32 *)0x1020D8 * (f32) M2C_FIELD(turnEntry, u8 *, 0);
        turnLimit = M2C_FIELD(turnEntry, u8 *, 1);
        clampBound = (f32) turnLimit;
        if ((clampBound < requestedTurn) || (clampBound = (f32) -(s32) turnLimit, (requestedTurn < clampBound))) {
            requestedTurn = clampBound;
        }
        turn_body_yaw_scaled(requestedTurn);
    }
}

