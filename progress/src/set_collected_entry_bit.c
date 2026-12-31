extern u8 gCollectedEntryFlags[];

void set_collected_entry_bit(s32 arg0) {
    s32 idx = arg0 / 8;
    s32 bit = arg0 - idx * 8;
    u8 m = 1 << bit;
    gCollectedEntryFlags[idx & 0xFF] |= m;
}

