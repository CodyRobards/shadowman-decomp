extern u8 D_8007DC29, D_80059088, D_8004638C;
extern s32 D_8007E03C, D_8007E044, D_8007E050;
extern struct { s32 first, second, enabled, special; } D_8007E038;
s32 func_802DA6E0(void);
void func_802DA5CC(s32);
void func_802295C0(void *, s32);
void func_802D980C(void *arg0) {
    s32 value, selected;
    if (D_8007DC29) {
        if (D_80059088 == 1) return;
        selected = D_8007E03C;
        goto call;
    }
    value = func_802DA6E0();
    if (value == 0) {
        D_8007DC29 = 1;
        return;
    }
    switch (value - 2) {
    case 0: D_8004638C = 1; func_802DA5CC(0); return;
    case 1: selected = D_8007E03C; break;
    case 2: selected = D_8007E050; break;
    case 3:
        if (D_8007E038.enabled) func_802295C0(arg0, D_8007E038.special);
        return;
    case 4: selected = D_8007E044; break;
    case 5: selected = D_8007E038.first; break;
    default: return;
    }
    if (!selected) return;
call:
    func_802295C0(arg0, selected);
}
