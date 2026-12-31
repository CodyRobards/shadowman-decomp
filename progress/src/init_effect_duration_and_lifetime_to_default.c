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
 * Effect init callback (dispatched through a class table): loads the fixed float constant at ROM
 * address 0x216318 and stores it into both timer fields at +0x2C and +0x30 (+0x30 is the lifetime
 * counted down by tick_effect_lifetime_and_finish_when_expired; spawn_child_effect_with_fields sets
 * the same pair to its timer value).
 */
void init_effect_duration_and_lifetime_to_default(void *effect) {
    f32 defaultDuration;

    defaultDuration = *(f32 *)0x216318;
    M2C_FIELD(effect, f32 *, 0x2C) = defaultDuration;
    M2C_FIELD(effect, f32 *, 0x30) = defaultDuration;
}

