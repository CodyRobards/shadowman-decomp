s8 *func_8011BA20(s8 *, s8, s32);
s32 func_80116410(void);
extern s32 D_80000300;
extern s8 D_80027720[];
extern s8 *D_80027780;
typedef struct Rec_func_80115D60_D_80027784 {
    u8 pad0[0x8];
    void * m8;
    s32 mC;
} Rec_func_80115D60_D_80027784;
extern Rec_func_80115D60_D_80027784 *D_80027784;
extern s8 D_800277B0;
extern s8 D_80027800;
extern s8 D_80027850;
extern volatile u32 D_A4400000;
void func_80115D60(void) {
    s32 sel;
    s32 sum;
    s8 *base;
    Rec_func_80115D60_D_80027784 *ptr;
    do { base = D_80027720; } while (0);
    do { func_8011BA20(base, 0, 0x60); } while (0);
    sel = D_80000300;
    do { D_80027784 = base + 0x30; } while (0);
    do { D_80027780 = base; } while (0);
    sum = base + 0x32;
    *(s16 *)sum = 1;
    *(s16 *)(base + 2) = 1;
    *(u32 *)(base + 0x34) = 0x80000000;
    *(u32 *)(base + 4) = 0x80000000;
    switch (sel) {
        sum = base + 0x38;
        case 0:
            *(s8 **)(base + 0x38) = &D_80027800;
            break;
        default:
            *(s8 **)(base + 0x38) = &D_800277B0;
            break;
        case 2:
            *(s8 **)sum = &D_80027850;
            break;
    }
    ptr = D_80027784;
    *(s16 *)ptr = 0x20;
    ptr->mC = *(s32 *)(ptr->m8 + 4);
    while ((*(volatile u32 *)0xA4400010) >= 0xB) {}
    D_A4400000 = 0;
    func_80116410();
}
