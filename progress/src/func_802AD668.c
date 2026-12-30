/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 play_sound_by_index(void *, s32);             /* extern */
s32 init_effect_lifetime();                            /* extern */

typedef struct { unsigned char pad_0[32]; float field_20; unsigned char pad_24[16]; int field_34; unsigned char pad_38[25]; signed char field_51; } __repair_record_arg0;
void func_802AD668(void *arg0) {
    init_effect_lifetime(arg0);
    ((__repair_record_arg0*)arg0)->field_34 = 0;
    ((__repair_record_arg0*)arg0)->field_20 = (f32) *(f32 *)0x216674;
    ((__repair_record_arg0*)arg0)->field_51 = 0;
    play_sound_by_index(arg0, 7);
}

