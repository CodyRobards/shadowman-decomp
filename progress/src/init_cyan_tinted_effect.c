#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
void *alloc_zeroed_block();
s32 init_effect_lifetime();

/**
 * Effect start callback (dispatched through the effect class table, like
 * init_scatter_effect): initialises the effect's lifetime, tints it
 * (red 0, green 0xB4, blue 0xFF), sets flags bit 0, stores the speed
 * constant at ROM 0x2169A4 and clears the word at +0x60, then allocates
 * the effect's zeroed 0x9C-byte data block at +0x0C and clears its first
 * two words if the allocation succeeded.
 */
void init_cyan_tinted_effect(EffectRecord *effect, s32 lifetimeArg) {
    void *effectData;
    u8 flags;
    f32 speed;

    init_effect_lifetime(effect, lifetimeArg);
    effect->green = 0xB4;
    effect->blue = 0xFF;
    flags = effect->flags;
    speed = *(f32 *)0x2169A4;
    effect->red = 0;
    effect->field_60 = 0;
    effect->flags = flags | 1;
    effect->speed = speed;
    effectData = alloc_zeroed_block(0x9C, 2, 0);
    effect->effectData = effectData;
    if (effectData != NULL) {
        *(s32 *)((u8 *)effectData + 0) = 0;
        *(s32 *)((u8 *)effectData + 4) = 0;
    }
}
