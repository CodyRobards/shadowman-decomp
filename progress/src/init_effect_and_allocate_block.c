typedef struct { unsigned char pad_0[12]; void * field_C; unsigned char pad_10[16]; float field_20; unsigned char pad_24[8]; float field_2C; float field_30; int field_34; unsigned char pad_38[25]; signed char field_51; } __repair_record_arg0;
void *alloc_zeroed_block(int, int, int);
void init_effect_lifetime(void);
/**
 * Initialises an effect record: calls init_effect_lifetime, zeroes the fields at +0x34 and +0x51, sets
 * +0x20 and the lifetime floats at +0x2C/+0x30 from ROM constants (0x2166BC / 0x2166C0), then
 * allocates a 0x9C-byte zeroed sub-block, stores it at +0xC, and zeroes its first and last (+0x98)
 * words.
 */
void init_effect_and_allocate_block(void *effect) {
    void *allocatedBlock;

    init_effect_lifetime();
    ((__repair_record_arg0*)effect)->field_34 = 0;
    ((__repair_record_arg0*)effect)->field_20 = *(f32 *)0x2166BC;
    ((__repair_record_arg0*)effect)->field_2C = *(f32 *)0x2166C0;
    ((__repair_record_arg0*)effect)->field_30 = *(f32 *)0x2166C0;
    ((__repair_record_arg0*)effect)->field_51 = 0;
    allocatedBlock = alloc_zeroed_block(0x9C, 2, 0);
    ((__repair_record_arg0*)effect)->field_C = allocatedBlock;
    if (allocatedBlock != NULL) {
        *(s32 *)((s8 *)allocatedBlock + 0) = 0;
        *(s32 *)((s8 *)allocatedBlock + 0x98) = 0;
    }
}

