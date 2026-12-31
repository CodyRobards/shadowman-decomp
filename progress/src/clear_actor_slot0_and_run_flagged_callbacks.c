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

M2C_UNK set_slot_actor(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK dispatch_flagged_callbacks(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK D_2CEBA4;

/**
 * Clears actor slot 0 (set_slot_actor(-1, 0) retires any actor in the
 * slot and empties its record), then runs the callback whose entry
 * point is the address of D_2CEBA4 on every object in the active
 * model's object list whose flags share bit 2 (flag mask 2, so the
 * team list is skipped). Reached through a function table rather than
 * a direct call. The callback lives in a segment that is not loaded
 * in this project, so D_2CEBA4 keeps its generated name.
 */
void clear_actor_slot0_and_run_flagged_callbacks(void) {
    set_slot_actor(-1, 0);
    dispatch_flagged_callbacks(2, &D_2CEBA4);
}
