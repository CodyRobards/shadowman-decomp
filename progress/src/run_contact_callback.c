extern s32 gEffectContactOwner;

void run_contact_callback(s32 arg0, void *arg1) {
    void (*temp_a1)(void *);

    temp_a1 = *(void (**)(void *))((s8 *)*(void **)((s8 *)arg1 + 0xC) + 0x20);
    if (temp_a1 != NULL) {
        gEffectContactOwner = arg0;
        if (*(s16 *)((s8 *)arg1 + 0x16) != 0x10) {
            temp_a1(arg1);
        }
    }
}

