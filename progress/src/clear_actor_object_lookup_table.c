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

M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK gActorObjectLookupTable;

/**
 * Zeroes the actor object lookup table at gActorObjectLookupTable (0x84 bytes, 33 s32 entries) via
 * set_mem. Called when resetting state to start a level; the per-type actor object init helpers
 * (init_actor_object3/4/5, spawn_actor) read individual entries from this table.
 */
void clear_actor_object_lookup_table(void) {
    set_mem(&gActorObjectLookupTable, 0, 0x84);
}

