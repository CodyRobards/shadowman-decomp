/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 play_sound_by_index(void *, s32);             /* extern */
s32 init_effect_lifetime();                            /* extern */

typedef struct { unsigned char pad_0[32]; float field_20; unsigned char pad_24[16]; int field_34; unsigned char pad_38[25]; signed char field_51; } __repair_record_arg0;
/**
 * Sets up an effect object (called through a table, no direct callers): initialises its lifetime with
 * init_effect_lifetime, zeroes the s32 at +0x34 and the s8 flag at +0x51, loads the f32 at +0x20 from
 * the constant at 0x216674, and plays sound index 7 on the effect.
 */
void setup_effect_and_play_sound(void *effect) {
    init_effect_lifetime(effect);
    ((__repair_record_arg0*)effect)->field_34 = 0;
    ((__repair_record_arg0*)effect)->field_20 = (f32) *(f32 *)0x216674;
    ((__repair_record_arg0*)effect)->field_51 = 0;
    play_sound_by_index(effect, 7);
}

