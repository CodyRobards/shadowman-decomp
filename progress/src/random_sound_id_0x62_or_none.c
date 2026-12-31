u32 randomNext(void);                     /* extern */

/**
 * Random sound selector (one of a family of tiny siblings in this
 * segment, each reached through a pointer/table): when bit 0x100 of
 * randomNext() is set return sound id 0x62, otherwise return -1
 * (no sound to play).
 */
s32 random_sound_id_0x62_or_none(void) {
    if (randomNext() & 0x100) {
        return 0x62;
    }
    return -1;
}
