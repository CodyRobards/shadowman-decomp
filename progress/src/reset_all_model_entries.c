typedef struct { char pad[0x14]; int f14; int f18; int f1c; int f20; int f24; int f28; char pad2[0x12]; unsigned char f3e; } A;
typedef struct { char pad[0x10]; int f10; char pad1[8]; short f1c; } B;
typedef struct { char pad[0x1C]; signed char f1c; char pad2[3]; A *a; B *b; } E;
extern unsigned int gHighestModelEntryIndex;
extern E *gModelEntries;

/**
 * Called during a same-level transition (from process_pending_level_transition, after
 * wait_for_pending_model_loads). For every model entry up to gHighestModelEntryIndex whose a-object is
 * present, it zeroes that object's state words at +0x14, +0x18, +0x1C, +0x20, +0x24, +0x28 and byte
 * +0x3E, zeroes its b-object's words at +0x10 and +0x1C, and marks the entry byte at +0x1C as -1.
 */
void reset_all_model_entries(void) {
    unsigned int entryIndex;
    for (entryIndex = 0; entryIndex <= gHighestModelEntryIndex; entryIndex++) {
        if (gModelEntries[entryIndex].a != 0) {
            gModelEntries[entryIndex].a->f18 = 0;
            gModelEntries[entryIndex].a->f14 = 0;
            gModelEntries[entryIndex].a->f1c = 0;
            gModelEntries[entryIndex].a->f20 = 0;
            gModelEntries[entryIndex].a->f24 = 0;
            gModelEntries[entryIndex].a->f28 = 0;
            gModelEntries[entryIndex].a->f3e = 0;
            gModelEntries[entryIndex].b->f10 = 0;
            gModelEntries[entryIndex].b->f1c = 0;
            gModelEntries[entryIndex].f1c = -1;
        }
    }
}

