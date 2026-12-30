typedef struct E { s8 a; s8 pad[5]; s16 b; s16 c; s16 d; } E;
extern E gPaletteCycleSlots[];
void func_80241E6C(void);

void func_80241EAC(void) {
    int i;
    func_80241E6C();
    for (i = 0; i < 8; i++) {
        gPaletteCycleSlots[i].a = 0;
        gPaletteCycleSlots[i].b = 0;
        gPaletteCycleSlots[i].c = 1;
        gPaletteCycleSlots[i].d = 0;
    }
}

