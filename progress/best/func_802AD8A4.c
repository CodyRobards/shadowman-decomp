s32 func_8021E990(s32, s32, u8, u8, s32, s32, f32, f32, s32, s32, s32, s32, s32);
s32 func_8025DAB8(s32 *, s32 *);
s32 func_8025DCDC(s32, s32, s32, s32);
s32 func_8025DD7C(s32 *, s32, s32, s32);
s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
extern s32 D_8002C1B0;
extern s32 D_8002C754;
extern u8 D_800619F0[];

void func_802AD8A4(void *arg0) {
    u8 pad[0x60];
    s32 sp48[7];
    s32 sp64;
    s32 sp30;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    s8 spA0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    
    s8 temp_v0;
    f32 temp_f5;

    if (0) pad[0] = 0;
    temp_v0 = *(s8 *)((u8 *)arg0 + 0x51);
    switch (temp_v0) {
        case 0:
            temp_v0_2 = func_80296738(0x26);
            D_8002C1B0 = temp_v0_2;
            if (temp_v0_2 != 0) {
                func_8021E990(*(s32 *)((u8 *)arg0 + 0x54), *(s32 *)((u8 *)arg0 + 0x58), D_800619F0[1], D_800619F0[2], *(s32 *)((u8 *)arg0 + 0x5C), 0x42400000, *(f32 *)0x216694, *(f32 *)0x216698, D_800619F0[0], D_800619F0[1], D_800619F0[2], D_800619F0[3], temp_v0_2);
            }
            break;
        case 1:
        case 2:
            temp_v0_3 = func_80296738(D_8002C754);
            if (temp_v0_3 != 0) {
                temp_v0_3 = (s32)((*(f32 *)((u8 *)arg0 + 0x30) / *(f32 *)((u8 *)arg0 + 0x2C)) * *(f32 *)0x21669C);
                if (temp_v0_3 > 0) {
                    if (temp_v0_3 >= 0x100) {
                        temp_v0_3 = 0xFF;
                    }
                    sp48[3] = *(s32 *)((u8 *)arg0 + 0x54);
                    sp48[4] = *(s32 *)((u8 *)arg0 + 0x58);
                    sp48[0] = *(s32 *)((u8 *)arg0 + 0x84);
                    sp48[5] = *(s32 *)((u8 *)arg0 + 0x5C);
                    sp48[1] = *(s32 *)((u8 *)arg0 + 0x88);
                    sp48[2] = *(s32 *)((u8 *)arg0 + 0x8C);
                    do { sp94 = func_802968C0(0x11, 0);
                    sp9C = 0;
                    sp98 = 0;
                    spA0 = 0xFF;
                    temp_f5 = *(f32 *)0x2166A0;
                    sp48[6] = temp_f5 - ((*(f32 *)((u8 *)arg0 + 0x30) / *(f32 *)((u8 *)arg0 + 0x2C)) * temp_f5);
                    func_8025DAB8(sp48, &sp64);
                    func_8025DCDC(temp_v0_3 & 0xFF, temp_v0_3 & 0xFF, temp_v0_3 & 0xFF, temp_v0_3 & 0xFF);
                    func_8025DD7C(&sp30, 6, 0x46, -1); } while (0);
                }
            }
            break;
    }
}
