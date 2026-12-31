/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
 * Initialises an effect's two lifetime fields (+0x2C and +0x30). When the effect has a linked object
 * (+0x08) whose own +0x08 points to a table of 0x50-byte records and the record selected by the
 * effect's index (+0x44) has a non-sentinel duration field (+0x24, compared against the float at
 * 0x21630C), both fields are set to the first record's duration; otherwise both are set to the default
 * duration at 0x216310.
 */
void init_effect_lifetime(void *effect) {
    f32 lifetime;
    f32 defaultLifetime;
    void *effectLink;
    void *lifetimeTable;

    effectLink = M2C_FIELD(effect, void **, 8);
    if (effectLink != NULL) {
        lifetimeTable = M2C_FIELD(effectLink, void **, 8);
        if (M2C_FIELD(((M2C_FIELD(effect, s32 *, 0x44) * 0x50) + lifetimeTable), f32 *, 0x24) != *(f32 *)0x21630C) {
            lifetime = M2C_FIELD(lifetimeTable, f32 *, 0x24);
            M2C_FIELD(effect, f32 *, 0x2C) = lifetime;
            M2C_FIELD(effect, f32 *, 0x30) = lifetime;
            return;
        }
    }
    defaultLifetime = *(f32 *)0x216310;
    M2C_FIELD(effect, f32 *, 0x30) = defaultLifetime;
    M2C_FIELD(effect, f32 *, 0x2C) = defaultLifetime;
}

