typedef struct { u32 w; } __attribute__((packed, may_alias)) UnalW;

extern u8 D_80058EF0[];
extern u8 D_8005901C[];
extern u8 D_80059086[];
s32 func_80118570(s32);
void func_80116EB0(void *a, void *b, s32 c, ...);

void func_80221EF0(void) {
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a2;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s32 var_v1;
    void *var_a1;
    u8 *var_s0;
    u8 *base = D_80059086;
    u32 w0, w1, w2;

    temp_a0 = func_80118570(1);
    w0 = ((UnalW *)(base - 0x162))->w;
    w1 = ((UnalW *)(base - 0x15E))->w;
    w2 = ((UnalW *)(base - 0x15A))->w;
    ((UnalW *)(base + 0))->w = w0;
    ((UnalW *)(base + 4))->w = w1;
    ((UnalW *)(base + 8))->w = w2;
    ((UnalW *)(base + 0xC))->w = ((UnalW *)(base - 0x156))->w;
    ((UnalW *)(base + 0x10))->w = ((UnalW *)(base - 0x152))->w;
    ((UnalW *)(base + 0x14))->w = ((UnalW *)(base - 0x14E))->w;
    ((UnalW *)(base + 0x18))->w = ((UnalW *)(base - 0x14A))->w;
    ((UnalW *)(base + 0x1C))->w = ((UnalW *)(base - 0x146))->w;
    ((UnalW *)(base + 0x20))->w = ((UnalW *)(base - 0x142))->w;
    ((UnalW *)(base + 0x24))->w = ((UnalW *)(base - 0x13E))->w;
    var_s0 = base - 0x17E;
    func_80118570(temp_a0);
    do { var_a2 = 0;
    var_a1 = var_s0;
    do {
        temp_a0_2 = *(s8 *)(var_s0 + var_a2 * 6 + 0x190);
        var_v1 = *(u16 *)(var_s0 + var_a2 * 6 + 0x18E);
        if (temp_a0_2 >= 0x1F) {
            var_v1 |= 0x20000;
        } else if (temp_a0_2 < -0x1E) {
            var_v1 |= 0x10000;
        }
        temp_a0_3 = *(s8 *)(var_s0 + var_a2 * 6 + 0x191);
        if (temp_a0_3 >= 0x1F) {
            var_v1 |= 0x40000;
        } else if (temp_a0_3 < -0x1E) {
            var_v1 |= 0x80000;
        }
        temp_v0 = *(s32 *)((u8 *)var_a1 + 0x1A8);
        *(s32 *)((u8 *)var_a1 + 0x1A8) = (s32)var_v1;
        *(s32 *)((u8 *)var_a1 + 0x1B8) = (s32)(var_v1 & ~temp_v0);
        var_a1 = (u8 *)var_a1 + 4;
        var_a2 += 1;
    } while ((temp_v0 = var_a2) < 4); } while (0);
    func_80116EB0(D_8005901C, D_80058EF0, 1);
    func_80116EB0(D_8005901C, D_80058EF0 + 0xC, 1);
}
