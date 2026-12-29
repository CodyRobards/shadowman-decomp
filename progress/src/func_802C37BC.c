extern int func_8023DF7C(void *, void *, int, int, int, int);
extern int func_802C43C0();
extern int gInputHeld;
extern char D_80075518[];
extern char gCamera[];

void func_802C37BC(void) {
    if (!(gInputHeld & 2)) {
        if (func_802C43C0() != 0) {
            func_8023DF7C(gCamera, D_80075518, 1, 0xA, 0x4B, 2);
        } else {
            func_8023DF7C(gCamera, D_80075518, 0, 0xA, 0x4B, 2);
        }
    }
}

