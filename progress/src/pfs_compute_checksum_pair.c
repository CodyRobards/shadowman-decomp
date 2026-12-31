/**
 * Computes the PFS checksum pair over 14 u16 words (0x1C bytes) at data: *sumOut accumulates each
 * word, *complementOut accumulates each word's bitwise complement (~word) (both zeroed first); always
 * returns 0. Called by pfs_mount and pfs_identify_pak to validate a Pak.
 */
s32 pfs_compute_checksum_pair(u16 *data, u16 *sumOut, u16 *complementOut) {
    u32 offset = 0;
    u16 word;
    *complementOut = 0;
    *sumOut = 0;
    do {
        word = *(u16 *)((u8 *)data + offset);
        offset += 2;
        *sumOut += word;
        *complementOut += ~word;
    } while (offset < 0x1C);
    return 0;
}

