extern s32 func_802D9E20(s32 *);
extern s32 D_80059648;
extern s32 D_8007DC30;
extern s32 D_8007E038;

void func_8022855C(void) {
    s32 *base;
    s32 p;
    p = D_80059648;
    base = &D_8007DC30;
    D_8007E038 = *(s32 *)(p + 8) + 0xF0;
    *(s32 *)((char *)&D_8007E038 + 4) = *(s32 *)(p + 8) + 0x118;
    *(s32 *)((char *)&D_8007E038 + 8) = *(s32 *)(p + 8) + 0x140;
    *(s32 *)((char *)&D_8007E038 + 0xC) = *(s32 *)(p + 8) + 0x190;
    *(s32 *)((char *)&D_8007E038 + 0x10) = *(s32 *)(p + 8) + 0x1B8;
    *(s32 *)((char *)&D_8007E038 + 0x14) = *(s32 *)(p + 8) + 0x1E0;
    *(s32 *)((char *)&D_8007E038 + 0x18) = *(s32 *)(p + 8) + 0x208;
    *(s32 *)((char *)&D_8007E038 + 0x30) = *(s32 *)(p + 8) + 0x320;
    *(s32 *)((char *)&D_8007E038 + 0x34) = *(s32 *)(p + 8) + 0x370;
    *(s32 *)((char *)&D_8007E038 + 0x38) = *(s32 *)(p + 8) + 0x348;
    *(s32 *)((char *)&D_8007E038 + 0x3C) = *(s32 *)(p + 8) + 0x398;
    *((char *)base + 0x3F3) = 1;
    *((char *)base + 0x3F4) = 2;
    *((char *)base + 0x3F1) = 0;
    *((char *)base + 0x3F2) = 0;
    *((char *)base + 0x3ED) = 3;
    *((char *)base + 0x3EE) = 7;
    do {
        *((char *)base + 0x3EF) = 3;
        *(s32 *)((char *)&D_8007E038 + 0x40) = *(s32 *)(p + 8) + 0x3C0;
        func_802D9E20(&D_8007E038);
    } while (0);
}
