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

M2C_UNK activate_object_and_reset_entity_pool(s32);                         /* extern */

/**
 * Script command handler (called through the dispatch table, like parse_text_script_command):
 * activates the object/model named by the s32 operand at record+4 via
 * activate_object_and_reset_entity_pool, then returns record+8, the next script record.
 */
void *activate_object_script_command(const void *record) {
    activate_object_and_reset_entity_pool(M2C_FIELD(record, const s32 *, 4));
    return record + 8;
}

