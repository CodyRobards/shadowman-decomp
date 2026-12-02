extern u8 D_8007E680[];
s32 func_801154E0(u16);
typedef struct { u8 b[0x30]; } P;
void func_80114F90(s32 n, s32 mode) {
    P p;
    s32 i;
    u8 *dst;
    u8 fill = 0xff;
    u8 *temp;

    dst = D_8007E680;
    p.b[1] = 3;
    dst[0x3c] = 1;
    temp = p.b;
    temp[0] = fill;
    p.b[3] = 2;
    *(u16 *)&p.b[4] = (mode << 5) | (func_801154E0(mode) & 0xff);
    p.b[2] = 0x21;
    for (i = 31; i >= 0; i--) {
        p.b[0x10 + i] = fill;
    }
    for (i = 0; i < n; i++) {
        { u8 *__fence_dst; do { __fence_dst = dst; } while (0); __fence_dst[i] = 0; }
    }
    do { *(P *)(dst + 0x10) = p; } while (0);
    dst[0x28] = 0xfe;
}
