extern s32 func_8010E590(s32 *, s32 *);
extern f32 func_80236880(void *, void *);
extern s32 func_80283AB8(s32 *);
extern s32 D_80033784;
extern s32 D_800337BC;
extern void *volatile D_8006A4FC;
extern u8 D_80075568[];
extern u8 *D_8007B1A0;
typedef struct { unsigned char pad_0[28]; float field_1C; unsigned char pad_20[81]; signed char field_71; } __repair_record_D_8006A4FC;
void func_80283A14(void) {
    struct { s32 f10; s32 f14; s32 f18; } __repair_frame;
    u8 *__base_D_80075568;
    if (((__repair_record_D_8006A4FC*)D_8006A4FC)->field_71 == *(s8 *)((__base_D_80075568 = D_80075568) + 0x71)) {
        do { do {
            __repair_frame.f10 = *(s32 *)(__base_D_80075568 + 0x24);
            __repair_frame.f14 = *(s32 *)(__base_D_80075568 + 0x28);
            __repair_frame.f18 = *(s32 *)(__base_D_80075568 + 0x2C);
        } while (0);
        *(f32 *)&__repair_frame.f14 += *(f32 *)0x214CE8;
        ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_1C =
            func_80236880((u8 *)D_8006A4FC + 0x24, __base_D_80075568 + 0x24) + *(f32 *)0x214CEC;
        if (*(u8 *)(D_8007B1A0 + 0x142) == 0) {
            func_80283AB8(&D_80033784);
            return;
        } } while (0);
        func_8010E590(&D_800337BC, (s32 *)((u8 *)&__repair_frame - 0x10));
    }
}
