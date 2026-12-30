typedef struct { u8 pad[3]; u8 flags; u8 rest[0x1C]; } Ent;
extern Ent gMenuEntries[];
extern s8 menuActorEntry[];

void func_8025EEF4(s32 arg0) {
    s32 mask;
    if (menuActorEntry[arg0] != -1) {
        mask = 0x20;
        if (arg0 == 0) {
            mask = 0x10;
        }
        gMenuEntries[menuActorEntry[arg0]].flags &= ~mask;
        gMenuEntries[menuActorEntry[arg0]].flags |= 8;
        menuActorEntry[arg0] = -1;
    }
}

