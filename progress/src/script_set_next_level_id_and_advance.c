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

extern s32 gNextLevelId;

/**
 * Script command handler (called through the dispatch table): copies the s32 operand at record+4 into
 * gNextLevelId, the level to load next, and returns record+8, the next script record.
 */
void *script_set_next_level_id_and_advance(void *record) {
    gNextLevelId = M2C_FIELD(record, s32 *, 4);
    return record + 8;
}

