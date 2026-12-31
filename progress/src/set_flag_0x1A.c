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

M2C_UNK set_flag(M2C_UNK);                     /* extern */

/**
 * Sets global flag 0x1A (bit 26): a thin wrapper that calls set_flag(0x1A), which ORs that bit into
 * the gFlags bit array used by level/stage trigger code to record which flags have fired. Called
 * through a pointer/table (no direct callers). The gameplay meaning of flag 0x1A is not evident from
 * this wrapper alone.
 */
void set_flag_0x1A(void) {
    set_flag(0x1A);
}

