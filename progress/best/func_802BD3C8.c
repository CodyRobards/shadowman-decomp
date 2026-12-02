typedef struct { s32 a; s32 b; s32 c; } Words3;
extern s32 D_8007558C;
extern s32 D_8007BDB8;
extern s8 D_800755D9;
extern s32 D_80045680;
extern s32 D_8002D2B4;
extern s32 D_80030C58;
extern s32 D_80030C74;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern s32 D_8004567C;
extern s32 D_80045678;
extern void *D_8005E9F0;
extern s32 D_8005EA0C;
extern s32 D_8005EA14;
extern s32 D_8006973C;
extern s32 D_800698A0;
extern s32 D_80074BFC;
extern void *D_80075510;
extern f32 D_80044E9C;
s32 func_80109318(s32, void *, s32);
s32 func_80237AA8(void *);
s32 func_80266BA4(s32);
s32 func_802D0B28(s32, s32, s32);

void func_802BD3C8(void *arg0, s32 arg1)
{
    s32 *p;
    func_802D0B28(D_8005EA14, arg1, 1);
    D_8002D2B4 = arg1;
    func_80109318(0x1FB, &D_8007558C, 0);
    D_80030C74 = 5;
    *((s16 *)((char *)D_80075510 + 0x16)) = 2;
    *(Words3 *)&D_8007558C = *(Words3 *)arg0;
    *(Words3 *)&D_8007BDB8 = *(Words3 *)arg0;
    *(s8 *)((char *)&D_8007558C + 0x4D) = (s8)arg1;
    D_800698A0 = *((s32 *)((char *)D_8005E9F0 + 0x10));
    D_80030E34 = D_80030E3C;
    if (D_800698A0 != 0)
    {
        D_8006973C = *((s16 *)((char *)D_8005E9F0 + 0x1C));
        func_80237AA8(D_8005E9F0);
    }
    D_80074BFC = 1;
    D_80045678 = 0;
    do { do { D_8004567C = 0x1F7;
    D_80045680 = 0;
    p = &D_80045680;
    *((f32 *)((char *)p + 4)) = *((f32 *)0x218138);
    *((f32 *)((char *)p + 8)) = *((f32 *)0x21813C); } while (0);
    D_80044E9C = *((f32 *)0x218140); } while (0);
    func_80266BA4(*((s32 *)(*((s32 *)((D_8005EA0C * 4) + D_80030C58)))));
    D_80030E34 = D_80030E3C;
}
