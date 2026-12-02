extern u32 D_8006973C;
extern void *D_800698A0;
extern void *D_8007BAF4;
extern void *D_8007BD64;

void func_80237AA8(void) {
    u32 i;
    u32 count;
    u8 *p;
    count = D_8006973C;
    for (i = 0; i < count; i++) {
        p = D_800698A0 + i * 0x5C;
        if (*(s16 *)p >= 6) {
            *(s16 *)p = -1;
            *(s32 *)(p + 0x34) = 0;
            *(s16 *)(p + 2) = 0;
            *(s32 *)(p + 0x2C) = 0;
        }
    }
    p = D_8007BAF4;
    while (p != NULL) {
        u8 *next = *(u8 **)(p + 0x3C);
        if (p[0x72] & 4) {
            *(s32 *)(p + 0x64) = 0;
        }
        p = next;
    }
    p = D_8007BD64;
    while (p != NULL) {
        u8 *next = *(u8 **)p;
        if (p[0x50] & 1) {
            *(s32 *)(p + 0x18) = 0;
        }
        p = next;
    }
}
