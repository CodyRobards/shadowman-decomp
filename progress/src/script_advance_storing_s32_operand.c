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

extern s32 D_80045C40;

/**
 * Script command handler (called through the dispatch table, like activate_object_script_command):
 * copies the s32 operand at record+4 into D_80045C40, the flags/state word also read and cleared by
 * the camera code (e.g. bit 0x400), and returns record+8, the next script record.
 */
void *script_advance_storing_s32_operand(void *record) {
    D_80045C40 = M2C_FIELD(record, s32 *, 4);
    return record + 8;
}

