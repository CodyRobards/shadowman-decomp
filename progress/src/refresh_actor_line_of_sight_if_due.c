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

M2C_UNK trace_line_of_sight(void *, void *, f32, M2C_UNK); /* extern */
extern s32 gTraceResult;
extern u16 gLineOfSightTraceBudget;
extern void *gActor;

/* Current actor (gActor) fields this refresh uses: flag word at +0x44
 * (bit 0x400 arms the line-of-sight recheck), the recheck timer at +0x6C,
 * the trace radius byte at +0x7C, and the two trace endpoints at +0xE4
 * and +0xF0. Read through gActor each time, never cached in a local: the
 * trace call may repoint gActor, and the hit store reloads it. */
typedef struct {
    u8 pad00[0x44];
    s32 flags;
    u8 pad48[0x6C - 0x48];
    f32 losRecheckTimer;
    u8 pad70[0x7C - 0x70];
    u8 losRadius;
    u8 pad7D[0xE4 - 0x7D];
    f32 losFrom[3];
    f32 losTo[3];
} ActorLineOfSightNode;

/**
 * Refreshes the current actor's line of sight when it comes due. If the
 * actor's 0x400 flag is set and its recheck timer (+0x6C) has reached the
 * ROM float at 0x213F04, it spends one unit of the global
 * gLineOfSightTraceBudget, clears the timer, and traces from the actor's
 * +0xE4 point to its +0xF0 point with radius byte +0x7C (mode 3); on a hit
 * (gTraceResult == 1) the timer is loaded with the ROM float at 0x213F08.
 * Returns 0 only when a recheck is due but the trace budget is exhausted,
 * so callers skip the actor for this frame; otherwise returns 1.
 */
s32 refresh_actor_line_of_sight_if_due(void) {
    if ((((ActorLineOfSightNode *)gActor)->flags & 0x400) && (((ActorLineOfSightNode *)gActor)->losRecheckTimer == *(f32 *)0x213F04)) {
        if (gLineOfSightTraceBudget != 0) {
            gLineOfSightTraceBudget -= 1;
            ((ActorLineOfSightNode *)gActor)->losRecheckTimer = 0.0f;
            trace_line_of_sight(((ActorLineOfSightNode *)gActor)->losFrom, ((ActorLineOfSightNode *)gActor)->losTo, (f32)((ActorLineOfSightNode *)gActor)->losRadius, 3);
            if (gTraceResult == 1) {
                ((ActorLineOfSightNode *)gActor)->losRecheckTimer = *(f32 *)0x213F08;
            }
            return 1;
        }
        return 0;
    }
    return 1;
}
