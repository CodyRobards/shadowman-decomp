typedef s32 M2C_UNK;
M2C_UNK func_8022EF10(f32, f32, f32, f32, s32, s32, M2C_UNK *);
M2C_UNK func_80239FCC(M2C_UNK *, f32 *, void *);
M2C_UNK func_802401D0(f32 *, f32 *, f32);
M2C_UNK func_80266C04(M2C_UNK, M2C_UNK *);
s32 func_80296738(M2C_UNK);
M2C_UNK func_802A2BE8(f32, f32);
extern M2C_UNK D_2A290C;
extern u16 D_8002C110;
extern u16 D_8002C112;
extern s32 D_8002C1B0;
extern u8 D_80036B18;
extern M2C_UNK D_80036BD0;
extern void *D_8005EA2C;
extern M2C_UNK D_8006A510;
extern s32 D_8006A5B4;
extern M2C_UNK D_8007BAD8;
extern M2C_UNK D_8007BAE8;
extern M2C_UNK D_8007BB10;
extern M2C_UNK D_8007BBC0;

void func_802A2A78(void) {
    void *p8005EA2C;
    void *p8005EA2C_entry;
    s32 sp20[3];
    s32 sp30[3];
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0f;
    s32 temp_v0;
    u8 *temp2;

    do {
    p8005EA2C_entry = D_8005EA2C;
    p8005EA2C = D_8005EA2C;
        ((s32 *)sp20)[0] = ((s32 *)p8005EA2C)[0];
    ((s32 *)sp20)[1] = ((s32 *)p8005EA2C)[1];
    p8005EA2C = D_8005EA2C;
    ((s32 *)sp20)[2] = ((s32 *)p8005EA2C)[2];
    p8005EA2C = D_8005EA2C;
    } while (0);
    func_80239FCC(&D_80036BD0, (f32 *)sp30, (u8 *)p8005EA2C + 0x3C);
    D_8006A5B4 = 3;
    *(f32 *)&sp30[0] += *(f32 *)&sp20[0];
    *(f32 *)&sp30[1] += *(f32 *)&sp20[1];
    *(f32 *)&sp30[2] += *(f32 *)&sp20[2];
    func_802401D0((f32 *)sp20, (f32 *)sp30, 1.0f);
    ((s32 *)&D_8007BAE8)[0] = sp20[0];
    ((s32 *)&D_8007BAE8)[2] = sp20[2];
    ((s32 *)&D_8007BAE8)[1] = sp20[1];
    ((s32 *)&D_8007BBC0)[0] = sp30[0];
    ((s32 *)&D_8007BBC0)[1] = sp30[1];
    ((s32 *)&D_8007BBC0)[2] = sp30[2];
    D_80036B18 = 0;
    temp2 = (u8 *)&D_8006A510;
    *(f32 *)&D_8007BB10 = (f32)*(f32 *)(temp2 + 0x80);
    *(f32 *)((u8 *)&D_8007BB10 + 4) = (f32)*(f32 *)((u8 *)&D_8006A510 + 0x84);
    *(f32 *)((u8 *)&D_8007BB10 + 8) = (f32)*(f32 *)((u8 *)&D_8006A510 + 0x88);
    func_80266C04(1, &D_2A290C);
    temp_v0 = func_80296738(0x35);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        f32 temp;
        temp_fv0f = *(f32 *)0x216064;
        temp_fa0 = (f32)(D_8002C110 >> 1);
        temp = (f32)(D_8002C112 >> 1);
        temp_fa1 = temp;
        if (D_80036B18 != 0) {
            func_802A2BE8(temp_fa0, temp_fa1);
            return;
        }
        do { func_8022EF10(temp_fa0, temp_fa1, temp_fv0f, temp_fv0f, 1, 0x46, &D_8007BAD8); } while (0);
    }
}
