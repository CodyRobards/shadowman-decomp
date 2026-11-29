extern void *D_8006A4FC;
extern void *D_8007AFF8;
s32 func_80113AD0();
void func_8023A0DC(s32, s32, f32, f32 *, void *);
void func_8023B094(void *);
void func_80270E0C(f32, s32);
void func_802737DC();
void func_80276EC0(f32, f32, s32, s32);

void func_80290098(f32 arg0) {
    f32 buf[2];
    u8 pad[16];
    s32 temp_ret;
    f32 z;

    if (0) pad[0] = 0;
    func_8023B094(D_8006A4FC);
    func_8023A0DC(0, 0, arg0, &buf[0], (u8 *)D_8006A4FC + 0x34);
    func_80276EC0(buf[0], *(f32 *)((u8 *)D_8006A4FC + 0x10), *(s32 *)&buf[1], 0x60);
    if (*(u8 *)((u8 *)D_8007AFF8 + 0x39) != 0) {
        z = 0.0f;
        *(f32 *)((u8 *)D_8006A4FC + 0xC) = z;
        *(f32 *)((u8 *)D_8006A4FC + 0x10) = z;
        *(f32 *)((u8 *)D_8006A4FC + 0x14) = z;
        if (*(u16 *)((u8 *)D_8007AFF8 + 0x9A) == 1) {
            func_802737DC();
            return;
        }
        temp_ret = func_80113AD0();
        func_80270E0C((f32)((s8)(temp_ret % 63) + 0x3F), temp_ret / 63);
    }
}
