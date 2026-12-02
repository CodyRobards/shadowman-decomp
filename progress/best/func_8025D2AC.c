extern u8 D_8007DB98;
extern char D_8007DB78[];
s32 func_8021FB8C();
s32 func_80228CE0();
s32 func_8022DEB0();
s32 func_80232310();
s32 func_80233CD8();
s32 func_802387D0();
s32 func_8023934C();
s32 func_80241EF8();
s32 func_8024249C();
s32 func_80242E68();
s32 func_8025D33C();
s32 func_8025D540();
s32 func_802610F4();
s32 func_802688E8();
s32 func_80268F50();
s32 func_80273634();
s32 func_80296D8C();
s32 func_8029FC10();
s32 func_802A6334();
s32 func_802B7760();
s32 func_802D65E8();
extern char D_209890[];
extern s32 D_8002C0F0;
extern s16 D_8002C110;
extern s16 D_8002C112;
extern u8 D_8002C1BD;
extern s32 D_8002D2B4;
extern char D_80036AF8[];
extern s32 D_800458F0;
extern u32 *D_8005387C;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern s32 D_80074BF0;
extern u8 D_8007C2E1;

void func_8025D2AC(void) {
    char *__base_D_209890;
    u32 *temp_v1;
    u8 *__base_D_8007DB98;

    __base_D_8007DB98 = &D_8007DB98;

    func_80241EF8();
    func_802387D0();
    func_802688E8();
    func_8024249C();
    do { if ((*__base_D_8007DB98) == 0) {
        func_80232310(func_80233CD8(D_8005EA14, D_8002D2B4));
    }
    if (!(D_8002C0F0 & 0x8000)) {
        if (D_8002C1BD != 0) {
            func_8025D33C();
            return;
        }
        temp_v1 = D_8005387C;
        D_8005387C += 2;
        temp_v1[0] = 0xE200001C;
        temp_v1[1] = 0x552078;
    }
    func_80273634();
    func_802B7760();
    if ((D_800458F0 != 0) && (D_8007C2E1 != 0)) {
        func_8021FB8C(0, 0, D_8002C110, D_8002C112, 2, 2, D_80036AF8, 0, 0, 3, 0, 0, 0, 0xFF);
    }
    func_8023934C(D_80074BF0);
    func_802610F4(D_8002D2B4);
    func_80296D8C();
    func_802A6334();
    if (D_8007DB78[6] != 0) {
        func_80228CE0();
    } } while (0);
    if ((*__base_D_8007DB98) == 0) {
        func_8029FC10();
    }
    if (D_800458F0 != 0) {
        func_802D65E8(0);
    }
    func_8022DEB0();
    func_80242E68();
    if ((D_8007DB78[6] == 0) && (D_800458F0 == 0)) {
        __base_D_209890 = D_209890;
        func_80268F50(*(s16 *)((D_80074BB0 * 0x34) + __base_D_209890 + 8));
    }
    func_8025D540();
}
