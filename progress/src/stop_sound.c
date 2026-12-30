typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;

M2C_UNK stop_sound_voice(s32);
M2C_UNK func_802391FC(void *);

void stop_sound(s8 *arg0) {
    s8 *temp_a0;

    if (arg0 != NULL) {
        temp_a0 = arg0 + 8;
        if (*(s32 *)(arg0 + 0x18) == 0x10 && (*(s32 *)(temp_a0 + 4) & 0x800000)) {
            stop_sound_voice(*(s8 *)(temp_a0 + 4));
        }
        func_802391FC(arg0);
    }
}

