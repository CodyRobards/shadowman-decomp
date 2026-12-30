typedef struct {
    s32 unk0;
    s32 unk4;
} Pair80075AA8;

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Pair80075AA8 unk18[5];
    u8 unk40[0x28];
} S80075AA8;

extern S80075AA8 gLevelGaugeState;
extern u8 gMenuArchive[];
extern u8 gLevelGaugeFrameBuffers[];
extern u8 D_8007DB84;
s32 func_8022EFF4();
void func_80268AC0();
void setMem();

s32 func_80268B14(f32 arg0, f32 arg1, s32 arg2, u8 arg3) {
    S80075AA8 *p;

    gLevelGaugeState.unk0 = arg0;
    gLevelGaugeState.unk4 = arg1;
    gLevelGaugeState.unk8 = 0;
    if (arg3 == 0) {
        gLevelGaugeState.unk10 = func_8022EFF4(gMenuArchive, 2, 0);
    } else {
        gLevelGaugeState.unk10 = func_8022EFF4(gMenuArchive, 3, 0);
    }
    {
        s32 v = func_8022EFF4(gMenuArchive, 0, 0);
        p = &gLevelGaugeState;
        p->unkC = v;
    }
    func_80268AC0(1, D_8007DB84);
    func_80268AC0(2, 1);
    func_80268AC0(4, 1);
    func_80268AC0(8, 1);
    func_80268AC0(0x10, 1);
    p->unk18[0].unk0 = 1;
    p->unk18[0].unk4 = 0xB4;
    p->unk18[4].unk0 = 1;
    p->unk18[4].unk4 = 0xB4;
    p->unk18[1].unk0 = 1;
    p->unk18[1].unk4 = 0xB4;
    p->unk18[2].unk0 = 1;
    p->unk18[2].unk4 = 0xB4;
    p->unk18[3].unk0 = 1;
    p->unk18[3].unk4 = 0xB4;
    setMem(p->unk40, 0, 0x28);
    setMem(gLevelGaugeFrameBuffers, 0, 0x400);
    return 1;
}

