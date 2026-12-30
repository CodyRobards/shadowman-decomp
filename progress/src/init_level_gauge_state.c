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
extern u8 gLevelGaugePart1DefaultOn;
s32 load_relocated_archive_entry();
void set_level_gauge_flag();
void setMem();

s32 init_level_gauge_state(f32 arg0, f32 arg1, s32 arg2, u8 arg3) {
    S80075AA8 *p;

    gLevelGaugeState.unk0 = arg0;
    gLevelGaugeState.unk4 = arg1;
    gLevelGaugeState.unk8 = 0;
    if (arg3 == 0) {
        gLevelGaugeState.unk10 = load_relocated_archive_entry(gMenuArchive, 2, 0);
    } else {
        gLevelGaugeState.unk10 = load_relocated_archive_entry(gMenuArchive, 3, 0);
    }
    {
        s32 v = load_relocated_archive_entry(gMenuArchive, 0, 0);
        p = &gLevelGaugeState;
        p->unkC = v;
    }
    set_level_gauge_flag(1, gLevelGaugePart1DefaultOn);
    set_level_gauge_flag(2, 1);
    set_level_gauge_flag(4, 1);
    set_level_gauge_flag(8, 1);
    set_level_gauge_flag(0x10, 1);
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

