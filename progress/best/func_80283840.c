void func_8023E724(s32, s32, f32 *, f32 *);
s32 func_8010E8F0(f32 *, void *, s32);
extern void *D_8007AFF8;
extern void *D_8007B1A0;
void func_80283840(void) {
    s32 input[3];
    s32 output[3];
    s32 x, y, z;
    s32 *temp;
    input[0] = 0;
    input[1] = 0;
    *(f32 *)&input[2] = *(f32 *)0x214CDC;
    func_8023E724(*(s32 *)((char *)D_8007AFF8 + 0x10C), 0x13, (f32 *)input, (f32 *)output);
    if (*((u8 *)D_8007B1A0 + 0x66) == 0) {
        f32 dx = *(f32 *)&output[0] - *(f32 *)((char *)D_8007B1A0 + 0x144);
        f32 dy = *(f32 *)&output[1] - *(f32 *)((char *)D_8007B1A0 + 0x148);
        f32 dz = *(f32 *)&output[2] - *(f32 *)((char *)D_8007B1A0 + 0x14C);
        if (*(f32 *)0x214CE0 < dx * dx + dy * dy + dz * dz) {
            if (func_8010E8F0((f32 *)output, (char *)D_8007B1A0 + 0x144, 0x41D80001) & 0xFF) *((u8 *)D_8007B1A0 + 0x66) = 1;
        }
    }
    temp = (s32 *)((char *)D_8007B1A0 + 0x144);
    x = output[0]; y = output[1]; z = output[2];
    *temp = x;
    *(s32 *)((char *)D_8007B1A0 + 0x148) = y;
    *(s32 *)((char *)D_8007B1A0 + 0x14C) = z;
}
