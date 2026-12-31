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

extern s32 D_8007C2B4;

/**
 * Table-dispatched record handler (no direct callers, like the neighbouring
 * play_screen_fade_record and advance_pending_model_record): raises the
 * .bss flag word D_8007C2B4 to 1 (its only writer in the split code; no
 * reader found - it may be polled through an aliased struct) and returns
 * the next 0x18-byte record. The record's own contents are not read.
 */
void *raise_global_flag_and_advance_record(void *record) {
    D_8007C2B4 = 1;
    return record + 0x18;
}
