extern struct { char pad[0xA]; s16 f; } D_8002D270[];
extern char gButtonCodeToggleFlags[];

void reset_button_code_sequences(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        gButtonCodeToggleFlags[i] = 0;
        D_8002D270[i].f = 0;
    }
}

