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
extern u8 gAreaId;

/**
 * Reads the next level id (s32 at +4) and area id (u8 at +0xB) from a 12-byte stream record into
 * gNextLevelId and gAreaId, and returns the cursor just past the record (record + 0xC) so the caller
 * can continue parsing. One of a series of tiny table-dispatched stream-step handlers here.
 */
void *read_level_id_and_area_id_from_record(void *record) {
    gNextLevelId = M2C_FIELD(record, s32 *, 4);
    gAreaId = M2C_FIELD(record, u8 *, 0xB);
    return record + 0xC;
}

