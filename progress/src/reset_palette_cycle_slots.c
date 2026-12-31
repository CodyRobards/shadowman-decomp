typedef struct E { s8 a; s8 pad[5]; s16 b; s16 c; s16 d; } E;
extern E gPaletteCycleSlots[];
void reset_palette_index_tables(void);

void reset_palette_cycle_slots(void) {
    int i;
    reset_palette_index_tables();
    for (i = 0; i < 8; i++) {
        gPaletteCycleSlots[i].a = 0;
        gPaletteCycleSlots[i].b = 0;
        gPaletteCycleSlots[i].c = 1;
        gPaletteCycleSlots[i].d = 0;
    }
}

