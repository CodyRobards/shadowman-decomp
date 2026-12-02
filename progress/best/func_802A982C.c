void func_802A7CD4(void);
s32 func_80113AD0(void);
void *func_80103878(s32, s32, s32);
f32 func_8022EC3C(void);
s32 func_80109918(void *, s32, s16);
extern s32 D_80075568;

void func_802A982C(void *arg0) {
    s32 *__base_D_80075568;
    char *c = (char *)arg0;
    s32 t;
    char *p;
    f32 z;

    do { func_802A7CD4();
    z = 0.0f;
    *(f32 *)(c + 0x98) = z;
    *(f32 *)(c + 0x90) = z;
    *(f32 *)(c + 0x60) = z;
    t = func_80113AD0();
    *(f32 *)(c + 0x88) = (f32)(t % 360);
    *(f32 *)(c + 0x94) = func_8022EC3C() + *(f32 *)0x216438;
    p = func_80103878(0xA8, 2, 0);
    *(char **)(c + 0xC) = p; } while (0);
    if (p != NULL) {
        do { *(char **)(p + 0x20) = p + 0x28;
        *(char **)(p + 0x28) = p + 0x30; } while (0);
        *(char **)(*(char **)(p + 0x20) + 4) = p + 0x6C;
        *(s32 *)(p + 4) = 0;
        *(s32 *)(p + 0) = 0;
    }
    if (*(u8 *)(c + 0x50) & 2) {
        do { do { do { do { __base_D_80075568 = &D_80075568; } while (0); } while (0); } while (0); } while (0);
        *(s32 *)(c + 0x60) = *(s32 *)((char *)__base_D_80075568 + 0x24);
        *(s32 *)(c + 0x64) = *(s32 *)((char *)__base_D_80075568 + 0x28);
        *(s32 *)(c + 0x68) = *(s32 *)((char *)__base_D_80075568 + 0x2C);
    }
    *(s32 *)(c + 0x1C) = func_80109918(c + 0x54, 0x7F, *(s16 *)0x216C26);
}
