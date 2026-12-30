typedef struct { s16 time; u8 unk2; u8 value; } Entry_3CC4;

extern Entry_3CC4 D_21AB8C[];
extern u8 D_80045C3C;
extern u8 gEntryTotals[2];
extern u8 D_8007C320;

void set_entry_totals_from_timed_table(void) {
    s32 i;

    if (D_8007C320 != 0) {
        gEntryTotals[0] = 4;
        gEntryTotals[1] = 0x18;
        D_8007C320 = 0;
        return;
    }
    i = D_80045C3C;
    D_80045C3C = i + 1;
    gEntryTotals[0] = D_21AB8C[i].time;
    {
        u8 value = D_21AB8C[(u8)i].value;
        s32 next = D_21AB8C[D_80045C3C].time;

        gEntryTotals[1] = value;
        if (next < 0) {
            D_80045C3C = 0;
        }
    }
}

