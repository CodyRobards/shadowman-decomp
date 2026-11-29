s32 func_8026FB28();
s32 func_8026FCC4(s32, f32, s32, s32, f32, s32, f32);
s32 func_80273800();
s32 func_802776D8(s32);
extern s32 D_212078;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern s32 D_8007AFC0;
extern s32 D_8007AFD0;
extern void *D_8007AFF8;
extern f32 D_8007B0A4;

s32 func_8026F9B4(s32 arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    u8 *temp;

    if (!(func_80273800() & 0xFFFF)) {
        return func_8026FB28();
    }
    temp_fv0f = *(f32 *)0x213F0C;
    temp_fv0 = *(f32 *)((u8 *)D_8007AFF8 + 0x6C);
    D_8007B0A4 = temp_fv0;
    if (temp_fv0 != temp_fv0f) {
        *(f32 *)((u8 *)D_8007AFF8 + 0x6C) = temp_fv0f;
        *(s32 *)((u8 *)D_8007AFF8 + 0x44) = *(s32 *)((u8 *)D_8007AFF8 + 0x44) & ~0x400;
    }
    if (D_8007B0A4 != 0.0f) {
        temp = (u8 *)&D_80075568;
        *(f32 *)((u8 *)&D_8007AFD0 + 0) = *(f32 *)(temp + 0x24);
        *(f32 *)((u8 *)&D_8007AFD0 + 8) = *(f32 *)((u8 *)&D_80075568 + 0x2C);
        *(f32 *)((u8 *)&D_8007AFD0 + 4) = *(f32 *)((u8 *)&D_80075568 + 0x28) + *(f32 *)0x213F10;
        *(f32 *)((u8 *)&D_8007AFC0 + 0) = *(f32 *)((u8 *)D_8006A4FC + 0x24);
        *(f32 *)((u8 *)&D_8007AFC0 + 4) = *(f32 *)((u8 *)D_8006A4FC + 0x28) + *(f32 *)(*(u8 *)((u8 *)D_8007AFF8 + 0x40) * 0x6C + (u8 *)&D_212078 + 0x30) + *(f32 *)0x213F14;
        *(f32 *)((u8 *)&D_8007AFC0 + 8) = *(f32 *)((u8 *)D_8006A4FC + 0x2C);
        func_8026FCC4(*(s32 *)&D_8007AFC0, *(f32 *)((u8 *)&D_8007AFC0 + 4), *(s32 *)((u8 *)&D_8007AFC0 + 8), *(s32 *)&D_8007AFD0, *(f32 *)((u8 *)&D_8007AFD0 + 4), *(s32 *)((u8 *)&D_8007AFD0 + 8), *(f32 *)0x213F18);
    } else {
        *(f32 *)((u8 *)D_8007AFF8 + 0x70) = *(f32 *)((u8 *)&D_80075568 + 0x24);
        *(f32 *)((u8 *)D_8007AFF8 + 0x74) = *(f32 *)((u8 *)&D_80075568 + 0x28);
        *(f32 *)((u8 *)D_8007AFF8 + 0x78) = *(f32 *)((u8 *)&D_80075568 + 0x2C);
        func_802776D8(arg0 & 0xFF);
    }
    return 1;
}
