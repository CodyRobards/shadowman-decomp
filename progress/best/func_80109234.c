extern int func_80265490(void);
extern int func_80108EEC(void);
extern volatile unsigned int D_00100640[];
extern volatile unsigned int D_80044E90;
void func_80109234(void) {
    s32 value;
    s32 index;
    if (func_80265490()) {
        value = 0x138;
    } else {
        value = func_80108EEC();
        index = (s16)value;
        if (index == -1) value = -1;
        else if ((u32)index < 0x13) {
            goto *D_00100640[index];
        } else value = 0x112;
    }
    return;
    L0: value=0x11E; goto done;
    L1: value=0x111; goto done;
    L2: value=0x11A; goto done;
    L3: value=0x120; goto done;
    L4: value=0x11B; goto done;
    L5: value=0x119; goto done;
    L6: value=0x115; goto done;
    L7: value=0x110; goto done;
    L8: value=0x11D; goto done;
    L9: value=0x113; goto done;
    L10: value=0x116; goto done;
    L11: value=0x118; goto done;
    L12: value=0x114; goto done;
    L13: value=0x117; goto done;
    L14: value=0x11D; goto done;
    L15: value=0x113; goto done;
    L16: value=0x116; goto done;
    L17: value=0x118; goto done;
    L18: value=0x114; goto done;
    done: return;
}
