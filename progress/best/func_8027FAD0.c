s32 func_80113AD0();
s32 func_8023A0DC(s32, s32, f32, void *, void *);
s32 func_8023B714();
s32 func_8027003C();
s32 func_8027006C();
s32 func_8027206C();
extern char D_800321A8[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern s32 D_8007B110;
extern f32 D_80214980;

void func_8027FAD0(void) {
    void *__repair_gptr1;
    s32 sp18[14], sp48;
    s32 temp_v0;
    s32 temp_v1;

    D_8007B110 = 0x4B0;
    func_8027003C();
    __repair_gptr1 = D_8006A4FC;
    ((char **)D_8007AFF8)[0x114 / 4] = D_800321A8;
    *(s32 *)((char *)D_8007AFF8 + 0x44) |= 4;
    *(f32 *)((char *)D_8007AFF8 + 0xB0) = *(f32 *)((char *)__repair_gptr1 + 0x24);
    *(f32 *)((char *)D_8007AFF8 + 0xB4) = *(f32 *)((char *)__repair_gptr1 + 0x28);
    *(f32 *)((char *)D_8007AFF8 + 0xB8) = *(f32 *)((char *)__repair_gptr1 + 0x2C);
    *(s16 *)((char *)D_8007AFF8 + 0x9C) = 0x12C;
    *(f32 *)((char *)D_8007AFF8 + 0xBC) = *(f32 *)((char *)__repair_gptr1 + 0x24);
    *(f32 *)((char *)D_8007AFF8 + 0xC0) = *(f32 *)((char *)__repair_gptr1 + 0x28) + D_80214980;
    *(f32 *)((char *)D_8007AFF8 + 0xC4) = *(f32 *)((char *)__repair_gptr1 + 0x2C);
    *(s16 *)((char *)D_8007AFF8 + 0x9E) = 0x320;
    *(s32 *)((char *)D_8007AFF8 + 0x48) &= ~0x40;
    *(s32 *)((char *)__repair_gptr1 + 0x18) = 0;
    temp_v0 = func_80113AD0();
    *(s32 *)((char *)D_8006A4FC + 0x20) = 0;
    temp_v1 = temp_v0 / 360;
    *(f32 *)((char *)D_8006A4FC + 0x1C) = (f32)(temp_v0 - temp_v1 * 360);
    func_8023B714((char *)D_8006A4FC + 0x18, &sp18, (char *)D_8006A4FC + 0x24, temp_v1 * 3);
    func_8023A0DC(0, 0, (f32)(func_80113AD0() % *(s16 *)((char *)D_8007AFF8 + 0x9C)), &sp48, &sp18);
    *(s16 *)((char *)D_8007AFF8 + 0xA2) = (s16)((func_80113AD0() & 0x3F) + 0x3F);
    *(f32 *)((char *)D_8006A4FC + 0x1C) = (f32)(func_80113AD0() % 360);
    *(s16 *)((char *)D_8007AFF8 + 0x90) = 0;
    func_8027206C(0, 0, D_8007AFF8);
    *(s32 *)((char *)D_8007AFF8 + 0x44) = (*(s32 *)((char *)D_8007AFF8 + 0x44) & ~2) | 0x100000;
    func_8027006C(D_8007AFF8);
}
