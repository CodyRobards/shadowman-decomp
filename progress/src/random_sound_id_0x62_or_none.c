u32 random_next(void);                     /* extern */

/**
 * Random sound selector (one of a family of tiny siblings in this
 * segment, each reached through a pointer/table): when bit 0x100 of
 * random_next() is set return sound id 0x62, otherwise return -1
 * (no sound to play).
 */
s32 random_sound_id_0x62_or_none(void) {
    if (random_next() & 0x100) {
        return 0x62;
    }
    return -1;
}
