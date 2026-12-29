s32 play_effect_sound(void *, s32);
s32 run_contact_callback(void *, void *);
s32 record_contact_hit(s32, void *, void *);

void func_802AFCC8(void *arg0, s32 arg1, void *arg2) {
    void *temp_a1;

    if (*(s8 *)((u8 *)arg0 + 0x51) >= 4) {
        if (arg1 == 1) {
            temp_a1 = *(void **)((u8 *)arg2 + 8);
            record_contact_hit(*(s32 *)((u8 *)temp_a1 + 0x6C), temp_a1, arg0);
            play_effect_sound(arg0, 5);
            return;
        }
        if (arg1 == 2) {
            run_contact_callback(arg0, arg2);
        }
    }
}

