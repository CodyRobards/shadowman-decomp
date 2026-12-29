typedef struct { u8 pad[0x3E]; u8 state; } Inner;
typedef struct { u8 pad[0x20]; Inner *p; u8 pad2[4]; } Ent;
extern void func_8022265C(void);
extern u32 D_8005E9D4;
extern Ent *gModelEntries;

void func_802D1834(void) {
    u32 i;
    for (i = 0; D_8005E9D4 >= i; i++) {
        Inner *p = gModelEntries[i].p;
        if (p == NULL || p->state != 3) continue;
        while (gModelEntries[i].p->state == 3) {
            func_8022265C();
        }
    }
}

