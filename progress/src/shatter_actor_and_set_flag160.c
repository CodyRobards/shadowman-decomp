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

void shatter_actor_into_fragments(void *actor);
void set_flag(s32 flagIndex);

/**
 * Destroy-style callback reached through a table (no direct callers
 * in the ROM): mark global flag 160 (0xA0) as set, then break the
 * actor up into flying fragments via shatter_actor_into_fragments.
 */
void shatter_actor_and_set_flag160(void *actor) {
    set_flag(0xA0);
    shatter_actor_into_fragments(actor);
}
