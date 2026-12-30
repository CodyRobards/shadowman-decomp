typedef struct { char pad[0x14]; int f14; int f18; int f1c; int f20; int f24; int f28; char pad2[0x12]; unsigned char f3e; } A;
typedef struct { char pad[0x10]; int f10; char pad1[8]; short f1c; } B;
typedef struct { char pad[0x1C]; signed char f1c; char pad2[3]; A *a; B *b; } E;
extern unsigned int gHighestModelEntryIndex;
extern E *gModelEntries;

void func_802D18FC(void) {
    unsigned int i;
    for (i = 0; i <= gHighestModelEntryIndex; i++) {
        if (gModelEntries[i].a != 0) {
            gModelEntries[i].a->f18 = 0;
            gModelEntries[i].a->f14 = 0;
            gModelEntries[i].a->f1c = 0;
            gModelEntries[i].a->f20 = 0;
            gModelEntries[i].a->f24 = 0;
            gModelEntries[i].a->f28 = 0;
            gModelEntries[i].a->f3e = 0;
            gModelEntries[i].b->f10 = 0;
            gModelEntries[i].b->f1c = 0;
            gModelEntries[i].f1c = -1;
        }
    }
}

