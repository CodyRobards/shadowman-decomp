s32 play_sound_by_index();
s32 init_effect_lifetime();

typedef struct { unsigned char pad_0[32]; float field_20; unsigned char pad_24[16]; float field_34; float field_38; unsigned char pad_3C[4]; int field_40; unsigned char pad_44[4]; unsigned char field_48; unsigned char field_49; signed char field_4A; unsigned char pad_4B[5]; unsigned char field_50; unsigned char pad_51[1]; short field_52; } __repair_record_arg0;

/**
 * Sets up an effect record (the scatter effect's start callback, dispatched through the effect class
 * table): initialises its lifetime, stores type/rate fields (7 at +0x40, 3 at +0x52) and two ROM float
 * constants, starts sound 0xB, then sets bytes at +0x48/+0x49 (0xFF/0xC8), clears +0x4A, sets flag bit
 * 0 at +0x50, and stores a third ROM float at +0x38.
 */
void init_scatter_effect(void *effect) {
    f32 field38Value;
    u8 flags;
    init_effect_lifetime(effect);
    ((__repair_record_arg0*)effect)->field_40 = 7;
    ((__repair_record_arg0*)effect)->field_52 = 3;
    ((__repair_record_arg0*)effect)->field_20 = *(f32 *)0x216394;
    ((__repair_record_arg0*)effect)->field_34 = *(f32 *)0x216398;
    play_sound_by_index(effect, 0xB);
    ((__repair_record_arg0*)effect)->field_48 = 0xFF;
    ((__repair_record_arg0*)effect)->field_49 = 0xC8;
    flags = ((__repair_record_arg0*)effect)->field_50;
    field38Value = *(f32 *)0x21639C;
    ((__repair_record_arg0*)effect)->field_4A = 0;
    ((__repair_record_arg0*)effect)->field_50 = flags | 1;
    ((__repair_record_arg0*)effect)->field_38 = field38Value;
}

