typedef struct { s32 a; u16 b; u16 p; s32 c; s16 d; } E;

void func_801056DC(E *arg0, s32 arg1) {
    u8 i;
    for (i = arg1 - 1; i != 0xFF; i--) {
        arg0->a = 0;
        arg0->b = 0xFFFF;
        arg0->c = 0;
        arg0->d = 0;
        arg0++;
    }
}
