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

/**
 * Frees one entity-pool light entry: marks its kind -1 (free/inactive,
 * so emit_entity_pool_lights skips it), clears its owner (+0x2C) and
 * the word at +0x02, and clears the kind-specific word at +0x34 when
 * it is nonzero. Called by the per-kind light handlers when the
 * entry's frame stamp is stale (not submitted this frame) and by the
 * puzzle controller when its effect light ends.
 */
void deactivate_light_pool_entry(EntityPoolLightEntry *entry) {
    entry->kind = -1;
    entry->owner = 0;
    if (entry->field34 != 0) {
        entry->field34 = 0;
    }
    entry->field02 = 0;
}
