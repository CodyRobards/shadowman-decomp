extern u8 gCollectedEntryFlags[];

/**
 * Marks a collected spirit entry as collected: sets the bit for bitIndex (the entry's bitIndex from
 * gEntryTable, passed by collect_entry) in the gCollectedEntryFlags bitfield, byte bitIndex/8, bit
 * bitIndex%8.
 */
void set_collected_entry_bit(s32 bitIndex) {
    s32 byteIndex = bitIndex / 8;
    s32 bitInByte = bitIndex - byteIndex * 8;
    u8 bitMask = 1 << bitInByte;
    gCollectedEntryFlags[byteIndex & 0xFF] |= bitMask;
}

