typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x1C];
} Rec80030630;

extern Rec80030630 gMenuEntries[];

s32 count_menu_entries(s32 arg0) {
    s32 count = 0;
    s32 i;

    switch (arg0) {
    case 0:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].unk0 == 0x1A) {
                if (gMenuEntries[i].unk3 & 0x38) {
                    count++;
                }
            }
        }
        return count;
    case 2:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].unk0 == 0x1E) {
                if (gMenuEntries[i].unk3 & 0x38) {
                    count++;
                }
            }
        }
        return count;
    case 1:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].unk0 == 0xC || gMenuEntries[i].unk0 == 0xD) {
                if (gMenuEntries[i].unk3 & 0x38) {
                    count++;
                }
            }
        }
        break;
    }
    return count;
}

