extern void *D_8007AFF8;
extern char D_2177EC[];
void func_8023E724(void *, s32, void *, f32 *);
void func_80234B70(f32 *);
void func_8011B910(f64);
void func_802A5EC4(f32 *, f32 *, void *, s32, s32, s32);
void func_802A1A98(f32 *, f32 *, s32 *, s32);

void func_8010E590(void *arg0, void *arg1) {
    f32 sp20[7];
    f32 sp30[3];
    f32 sp50[3];
    s32 sp40;
    s32 sp48;
    f32 sp44;
    void *temp_v0;
    f32 *fp;
    f32 a, b, c;

    func_8023E724(*(void **)((u8 *)D_8007AFF8 + 0x10C), *(s32 *)((u8 *)arg0 + 0x18), arg0, sp20);
    a = *(f32 *)((u8 *)arg0 + 0xC);
    temp_v0 = (u8 *)*(void **)((u8 *)*(void **)((u8 *)D_8007AFF8 + 0x10C) + 0x40) + (*(s32 *)((u8 *)arg0 + 0x18) << 6);
    b = *(f32 *)((u8 *)arg0 + 0x10);
    c = *(f32 *)((u8 *)arg0 + 0x14);
    sp30[0] = a * *(f32 *)((u8 *)temp_v0 + 0x0) + b * *(f32 *)((u8 *)temp_v0 + 0x4) + c * *(f32 *)((u8 *)temp_v0 + 0x8);
    sp30[2] = a * *(f32 *)((u8 *)temp_v0 + 0x20);
    sp30[1] = a * *(f32 *)((u8 *)temp_v0 + 0x10) + b * *(f32 *)((u8 *)temp_v0 + 0x14) + c * *(f32 *)((u8 *)temp_v0 + 0x18);
    sp50[0] = ((f32 *)arg1)[0] - sp20[0];
    sp50[1] = ((f32 *)arg1)[1] - sp20[1];
    sp50[2] = ((f32 *)arg1)[2] - sp20[2];
    do { do { func_80234B70(sp50);
    func_8011B910((f64)(*(f32 *)((u8 *)arg0 + 0x1C) * *(f32 *)0x1020D0));
    func_802A5EC4(sp20, sp50, D_2177EC + (*(s32 *)((u8 *)arg0 + 0x20) << 5), 0, 1, *(u8 *)((u8 *)D_8007AFF8 + 0x40)); } while (0); } while (0);
    sp40 = 0;
    sp48 = 0;
    sp44 = *(f32 *)((u8 *)arg0 + 0x24);
    if (*(s32 *)((u8 *)arg0 + 0x28) != -1) {
        func_802A1A98(sp20, sp30, &sp40, *(s32 *)((u8 *)arg0 + 0x28));
    }
}
