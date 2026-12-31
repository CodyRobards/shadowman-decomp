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
 * Rebuilds a 32-bit pointer/word from two stored 16-bit halves: lowHalf masked to 16 bits ORed with
 * highHalf << 16. Actor-object code calls it with the u16 pair at actor+0x94 (low) / +0x92 (high) to
 * recover the pointer it had split for storage.
 */
s32 make_pointer_from_halves(s32 lowHalf, s32 highHalf) {
    lowHalf &= 0xFFFF;
    return lowHalf | (highHalf << 0x10);
}

