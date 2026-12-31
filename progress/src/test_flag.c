extern unsigned char gCollectedEntryFlags[];
static inline u8 get_byte(u8 idx) {
    return gCollectedEntryFlags[idx];
}
/**
 * Test one bit of the collected-entry flags: entryId selects the bit (entryId % 8) in byte entryId / 8
 * of gCollectedEntryFlags, and the result is that bit's value (nonzero when set). Callers use it to
 * skip effects and actor spawns whose entry was already collected.
 */
s32 test_flag(s32 entryId) {
    s32 flagBit = 1 << (entryId % 8);
    return get_byte(entryId / 8) & flagBit;
}

