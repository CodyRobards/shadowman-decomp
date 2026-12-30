extern s32 func_80265490(void);
extern s32 find_lowest_contact_category(void);
extern u32 gApproachPlaced;
s32 func_80109234(void) {
    s32 index;
    gApproachPlaced = 0;
    if (func_80265490()) return 0x138;
    index = (s16)find_lowest_contact_category();
    if (index == -1) return -1;
    switch (index) {
    case 15: return 0x11E;
    case 16: return 0x111;
    case 17: return 0x11A;
    case 3:
    case 18: return 0x120;
    case 2: return 0x11B;
    case 4: return 0x119;
    case 8: return 0x115;
    case 12: return 0x110;
    case 11: return 0x11D;
    case 6: return 0x113;
    case 7: return 0x116;
    case 14: return 0x118;
    case 5:
    case 9: return 0x114;
    case 10: return 0x117;
    case 0: return -1;
    case 1:
    case 13:
    default: return 0x112;
    }
}
