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
 * Resets an effect's lifetime: sets both lifetime fields (+0x2C total and +0x30 remaining, the pair
 * init_effect_lifetime initializes) to the pooled float at 0x216744, and clears bit 2 of the flags
 * byte at +0x50. Called through a pointer/table (no direct callers), likely an effect init/reset hook;
 * the pooled constant's numeric value was not readable from the ROM tools.
 */
void reset_effect_lifetime_and_clear_flag(void *effect) {
    f32 lifetime;

    lifetime = *(f32 *)0x216744;
    M2C_FIELD(effect, f32 *, 0x2C) = lifetime;
    M2C_FIELD(effect, f32 *, 0x30) = lifetime;
    M2C_FIELD(effect, u8 *, 0x50) = (u8) (M2C_FIELD(effect, u8 *, 0x50) & 0xFB);
}

