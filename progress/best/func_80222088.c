extern s32 D_00200150[];
extern u8 D_80058F08[];
extern u8 D_80058F4C[];
extern s32 func_802DD030(void *, void *, u8);
extern s32 func_802DCAF0(void *, u8, s32);
extern s32 func_802DCD30(void *, s32);
extern s32 func_802DE000(void *);
extern s32 func_802DC650(void *, u16, s32, s32, s32);
extern s32 func_802DC050(void *, u16, s32, s32, s32, s32, s32);
extern s32 func_802DDBC0(void *, u8, u8, s32, s32, s32);
typedef struct { s32 unk0; s32 unk4; u16 unk8; u8 padA[4]; s32 unkE; } S_cmd;
s32 func_80222088(s32 *arg0) {
    S_cmd *p;
    s32 result = 0;
    switch (arg0[0]) {
    case 0:
        result = func_802DD030(D_80058F08, D_80058F08 + 0x44, ((u8 *)arg0)[4]);
        break;
    case 1:
        result = func_802DCAF0(D_80058F4C, ((u8 *)arg0)[5], arg0[5]);
        break;
    case 2:
        result = func_802DCD30(D_80058F4C, arg0[4]);
        break;
    case 3:
        result = func_802DE000(D_80058F4C);
        break;
    case 4: {
        p = (S_cmd *)arg0[5];
        do { result = func_802DC650(D_80058F4C, p->unk8, p->unk4, p->unkE, p->unk0 + 0xA); } while (0);
        break;
    }
    case 5: {
        p = (S_cmd *)arg0[5];
        do { result = func_802DC050(D_80058F4C, p->unk8, p->unk4, p->unkE, arg0[2], arg0[4], arg0[6]); } while (0);
        break;
    }
    case 6:
        result = func_802DDBC0(D_80058F4C, ((u8 *)arg0)[5], ((u8 *)arg0)[7], arg0[3], arg0[2], arg0[5]);
        break;
    }
    return result;
}
