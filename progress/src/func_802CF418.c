extern int gActorSlots[];
extern char D_80075518[];
extern char gCamera[];
s32 func_8023DF7C();

void func_802CF418(void) {
    if (gActorSlots[1] == 6) {
        func_8023DF7C(gCamera, D_80075518, 0x10A, 0xA, 0x28, 0);
    } else if (gActorSlots[5] == 6) {
        func_8023DF7C(gCamera, D_80075518, 0x10B, 0xA, 0x28, 1);
    }
}

