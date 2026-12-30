s32 func_80109DBC();
s32 func_8010E86C();
s32 func_8021DD0C();
s32 func_80225CD0();
s32 func_80232DB0();
s32 func_80233F78();
s32 func_80239174();
s32 func_802422FC();
s32 func_802429C0();
s32 func_80242A20();
s32 func_80242B40();
s32 func_80260CA0();
s32 func_80260E74();
s32 func_80262CA0();
s32 func_80268840();
s32 func_80268B14(f32, f32, f32, u8);
s32 set_level_spawn_data();
s32 flag_is_set();
s32 func_80275578();
s32 func_8029225C();
s32 func_802D0850();
s32 set_active_model();
s32 func_802D1F54();
s32 func_802D2C6C();
void func_802566A8();
void func_80248D18();
void func_80259A2C();
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[0xC];
} LevelInfo;
extern const LevelInfo gLevels[];
extern char D_209F38[];
extern char D_2C0674[];
extern s32 D_8002C0F0;
extern s32 gActiveModelId;
extern s32 D_800305A0;
extern s16 D_80052770;
extern s32 D_8005E90C;
extern s32 gObjectList;
extern s32 D_80072CB0;
extern s32 gLevelId;
extern s32 D_80074BF0;
extern char D_80074F70[];
extern s32 D_80075510;

void func_8025BF90(s32 arg0) {
    gLevelId = arg0;
    D_8005E90C = func_8021DD0C(gLevels[arg0].unkC, gLevels[arg0].unk16);
    func_80232DB0(gLevels[arg0].unkC, gLevels[arg0].unk14);
    gActiveModelId = 0;
    func_80262CA0();
    func_80233F78(D_80074F70);
    if (gLevels[arg0].unk10 == -1) {
        D_800305A0 = 0;
    } else {
        D_800305A0 = 1;
        func_80268840(gLevels[arg0].unkC, gLevels[arg0].unk10, gLevels[arg0].unk12);
    }
    D_80075510 = func_80239174(D_80074BF0, 0, 0, D_2C0674, 0x20);
    func_80268B14(236.0f, 160.0f, 64.0f, gLevels[arg0].unk9);
    D_80052770 = 2;
    if (gLevels[arg0].unk18 != -1) {
        func_8029225C(gLevels[arg0].unkC, gLevels[arg0].unk18);
    }
    func_80275578();
    func_8010E86C();
    func_80260E74();
    func_802429C0();
    set_level_spawn_data();
    if (gLevels[arg0].unk1A != -1 && (D_8002C0F0 & 0x20)) {
        func_80260CA0(gLevels[arg0].unkC, gLevels[arg0].unk1A);
    }
    func_802D0850(D_209F38);
    if (gLevels[arg0].unk1C != -1) {
        func_80242A20(gLevels[arg0].unkC, gLevels[arg0].unk1C, gLevels[arg0].unk1E);
    }
    if (gLevels[arg0].unk22 != -1) {
        func_80242A20(gLevels[arg0].unkC, gLevels[arg0].unk22, gLevels[arg0].unk24);
    }
    if (gLevels[arg0].unk26 != -1) {
        func_80242B40(gLevels[arg0].unkC, gLevels[arg0].unk26);
    }
    if (gLevels[arg0].unk20 != -1) {
        func_802D2C6C(gLevels[arg0].unkC, gLevels[arg0].unk20);
    }
    switch (gLevelId) {
    case 8:
        func_802566A8();
        break;
    case 1:
    case 17:
        func_80248D18(D_80072CB0);
    case 3:
    case 19:
        func_80259A2C();
        break;
    }
    set_active_model(gObjectList, gLevels[arg0].unk4, 1);
    gActiveModelId = gLevels[arg0].unk4;
    func_80109DBC();
    func_802D1F54();
    func_80225CD0();
    switch (gLevelId) {
    case 0xC:
        if (flag_is_set(0x63)) {
            func_802422FC();
        }
        break;
    case 0xE:
        if (flag_is_set(0x64)) {
            func_802422FC();
        }
        break;
    }
}
