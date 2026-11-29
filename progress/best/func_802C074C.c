extern s32 D_80044FB8;
extern s32 D_80075518[];
extern s32 D_8007555C;
extern s32 D_80075568[];
void func_8023DF7C(void *, void *, s32, s32, s32, s32);

void func_802C074C(s32 arg0, s32 arg1, s32 arg2) {
    s32 id;
    s32 flag;
    if (arg0 + 1U >= 32U) {
        if (arg1 != 0) {
            *(s32 *)(D_8007555C + 0x20C) = 0;
        } else {
            *(s32 *)(D_8007555C + 0x14C) = 0;
        }
        func_8023DF7C(D_80075568, D_80075518, -1, 10, arg2, arg1);
        return;
    }
    switch (arg0 + 1) {
    case 1:
        if (D_80044FB8 != 0) {
            if (arg1 != 0) {
                *(s32 *)(D_80075518[0x44 / 4] + 0x20C) = 0;
                id = 0xC8; flag = 1;
            } else {
                *(s32 *)(D_80075518[0x44 / 4] + 0x14C) = 0;
                id = 0xD4; flag = 0;
            }
        } else if (arg1 != 0) { id = 0xCA; flag = 1; }
        else { id = 0xD6; flag = 0; }
        break;
    case 2: id=arg1 ? 0xE2:0xE0; flag=arg1!=0; break;
    case 3: id=arg1 ? 0xE8:0xE6; flag=arg1!=0; break;
    case 4: id=arg1 ? 0xED:0xEA; flag=arg1!=0; break;
    case 5: id=arg1 ? 0xF9:0xF6; flag=arg1!=0; break;
    case 6: id=arg1 ? 0xF3:0xF0; flag=arg1!=0; break;
    case 7: id=arg1 ? 0xFE:0xFC; flag=arg1!=0; break;
    case 8: id=arg1 ? 0x101:0x100; flag=arg1!=0; break;
    case 9: id=arg1 ? 0xC1:0xC0; flag=arg1!=0; break;
    case 10: id=arg1 ? 0x107:0x106; flag=arg1!=0; break;
    case 11: id=arg1 ? 0x109:0x108; flag=arg1!=0; break;
    case 12: id=arg1 ? 0x10D:0x10C; flag=arg1!=0; break;
    case 13: id=arg1 ? 0x10B:0x10A; flag=arg1!=0; break;
    default: id=-1; flag=arg1; break;
    }
    func_8023DF7C(D_80075568, D_80075518, id, 10, arg2, flag);
}
