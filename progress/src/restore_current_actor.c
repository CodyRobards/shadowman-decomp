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

extern s32 gBody;
extern s32 gSavedActor;
extern s32 gActor;
extern s32 gSavedBody;

/**
 * Restores the previously saved current actor/body pair: copies gSavedBody back into gBody and
 * gSavedActor back into gActor. This undoes set_current_actor, which saved the pair before switching
 * to another body's actor, so callers can return to their own actor context.
 */
void restore_current_actor(void) {
    gBody = gSavedBody;
    gActor = gSavedActor;
}

