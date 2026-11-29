s32 func_801043F8(s32, s32, s32);
void osCreateMesgQueue(void *mq, void *msg, s32 count);
extern u32 D_80000318;
extern u8 D_8002C1C0[];
extern u8 D_80052800[];
extern u8 D_80053860[];

void func_8021DD60(void) {
    s32 size = 0x8000;
    s32 base;
    s32 end;
    u8 *q;

    if (D_80000318 > 0x400000U) {
        size = 0x20000;
    }
    base = func_801043F8(size, 4, 0);
    q = D_8002C1C0;
    *(s32 *)(q + 0x28) = base;
    do { end = base + size;
    *(s32 *)(q + 0x2C) = end;
    *(s32 *)(q + 0x68) = base;
    *(s32 *)(q + 0xA8) = base;
    *(s32 *)(q + 0x6C) = end;
    *(s32 *)(q + 0xAC) = end;
    osCreateMesgQueue(D_80053860, D_80052800, 3); } while (0);
}
