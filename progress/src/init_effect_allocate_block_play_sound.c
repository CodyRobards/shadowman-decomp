void *alloc_zeroed_block(s32, s32, s32);
s32 play_sound_by_index(void *, s32);
void init_effect_lifetime(void *);

typedef struct {
    unsigned char pad_0[12];
    void *subBlock;
    unsigned char pad_10[16];
    float field_20;
    unsigned char pad_24[8];
    float lifeMax;
    float lifeRemaining;
    int field_34;
    unsigned char pad_38[25];
    signed char field_51;
} EffectInitRecord;

/**
 * Initialises an effect record: sets its lifetime floats via
 * init_effect_lifetime, zeroes the fields at +0x34 and +0x51, sets the
 * float at +0x20 from the ROM constant at 0x216748, then allocates a
 * 0x9C-byte zeroed sub-block and stores it at +0xC. When the allocation
 * succeeds, the sub-block's first and last (+0x98) words are zeroed and
 * sound 0x20 is played on the effect.
 */
void init_effect_allocate_block_play_sound(EffectInitRecord *effect) {
    register void *subBlock;

    init_effect_lifetime(effect);
    effect->field_34 = 0;
    effect->field_20 = (f32) *(f32 *)0x216748;
    effect->field_51 = 0;
    subBlock = alloc_zeroed_block(0x9C, 2, 0);
    effect->subBlock = subBlock;
    if (subBlock != (unsigned)NULL) {
        (*(s32 *)((char *)(subBlock) + 0)) = 0;
        (*(s32 *)((char *)(subBlock) + 0x98)) = 0;
        play_sound_by_index(effect, 0x20);
    }
}
