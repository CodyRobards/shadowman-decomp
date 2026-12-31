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

M2C_UNK parse_pif_status_responses(M2C_UNK *, s32);              /* extern */

/**
 * Parses the PIF controller status responses into the caller's OSContStatus array (a stack buffer in
 * run_controller_pak_thread). The present-controller mask parse_pif_status_responses writes to the
 * local is discarded by this wrapper.
 */
void unpack_controller_status_data(s32 arg0) {
    M2C_UNK sp10;

    parse_pif_status_responses(&sp10, arg0);
}

