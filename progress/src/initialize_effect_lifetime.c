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

M2C_UNK init_effect_lifetime();                            /* extern */

/**
 * Initializes an effect's lifetime: a thin wrapper that forwards its effect pointer unchanged in $a0
 * to init_effect_lifetime, which sets the effect's two lifetime fields (+0x2C/+0x30) from its linked
 * object's record table or a default duration. Called through a pointer/table (no direct callers).
 */
void initialize_effect_lifetime(void) {
    init_effect_lifetime();
}

