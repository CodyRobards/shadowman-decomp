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
 * Writes value to the RSP SP_STATUS register at 0xA4040010 (halt/interrupt/clear-status bits, e.g.
 * 0x125 to start a task, 0x400 to clear status). MMIO address must stay literal to match.
 */
void sp_write_status(s32 status) {
    *(volatile s32 *)0xA4040010 = status;
}

