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

M2C_UNK retire_actor(s32);                         /* extern */
extern s32 gCurrentActorEntry;

/**
 * Retires the actor entry currently being processed (gCurrentActorEntry, set by the per-entry update
 * dispatcher before calling the entry's update function): hands it to retire_actor, which marks it
 * retiring (state 0x10) and links it onto the immediate-retire or destroy queue.
 */
void retire_current_actor(void) {
    retire_actor(gCurrentActorEntry);
}

