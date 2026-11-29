extern char D_80034B78[];
extern s32 D_80075568[];
s32 func_8010E590();

void func_802876D4(void) {
    struct {
        s32 f10;
        s32 f14;
        s32 f18;
    } __repair_frame;

    __repair_frame.f10 = D_80075568[9];
    __repair_frame.f14 = D_80075568[10];
    __repair_frame.f18 = D_80075568[11];
    do { *(f32 *)&__repair_frame.f14 += *(f32 *)0x214FFC;
    func_8010E590(D_80034B78, &__repair_frame); } while (0);
}
