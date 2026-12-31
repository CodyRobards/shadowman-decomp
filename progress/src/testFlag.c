extern unsigned char gCollectedEntryFlags[];
static inline u8 get_byte(u8 idx) {
    return gCollectedEntryFlags[idx];
}
s32 testFlag(s32 arg0) {
    s32 m = 1 << (arg0 % 8);
    return get_byte(arg0 / 8) & m;
}

