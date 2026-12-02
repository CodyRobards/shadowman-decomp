extern void *D_8006A4FC;
extern void *D_8007AFF8;
s32 func_80113AD0();
void func_8023B714(void *, s32 *, void *, void *);
void func_8023A0DC(f32, f32, f32, f32 *, s32 *);
void func_802776D8(u8);

void func_80290320(void) {
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    s32 sp18[8];
    s32 v;

    *(s32 *)((u8 *)D_8006A4FC + 0x18) = 0;
    v = func_80113AD0();
    *(s32 *)((u8 *)D_8006A4FC + 0x20) = 0;
    *(f32 *)((u8 *)D_8006A4FC + 0x1C) = (f32)(v % 360);
    func_8023B714((u8 *)D_8006A4FC + 0x18, (void *)sp18, (u8 *)D_8006A4FC + 0x24, D_8006A4FC);
    func_8023A0DC(0.0f, 0.0f, (f32)(func_80113AD0() % *(s16 *)((u8 *)D_8007AFF8 + 0x9E)), &sp48, sp18);
    *(f32 *)((u8 *)D_8007AFF8 + 0x70) = *(f32 *)((u8 *)D_8007AFF8 + 0xBC) + sp48;
    *(f32 *)((u8 *)D_8007AFF8 + 0x74) = *(f32 *)((u8 *)D_8007AFF8 + 0xC0) + sp4C;
    *(s16 *)((u8 *)D_8007AFF8 + 0x90) = 1;
    *(f32 *)((u8 *)D_8007AFF8 + 0x78) = *(f32 *)((u8 *)D_8007AFF8 + 0xC4) + sp50;
    *(s16 *)((u8 *)D_8007AFF8 + 0xA0) = (s16)((func_80113AD0() & 0xF) + 7);
    func_802776D8(*(u8 *)((u8 *)D_8007AFF8 + 0x3B));
    *(f32 *)((u8 *)D_8006A4FC + 0x1C) = (f32)*(u16 *)((u8 *)D_8007AFF8 + 0x2C);
}
