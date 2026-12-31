/**
 * Computes the Controller Pak (PFS) CRC-8 (polynomial 0x85, initial value 0) over 32 data bytes,
 * followed by one extra zero byte that flushes the register. Used by osPfsRawRead/osPfsRawWrite and
 * the controller motor on/off routines.
 */
s32 pfs_data_crc(u8 *arg0) {
    u8 crc = 0;
    s32 i;
    s32 bit;
    for (i = 0; i < 0x21; i++) {
        for (bit = 7; bit >= 0; bit--) {
            u8 poly = (crc & 0x80) ? 0x85 : 0;
            crc <<= 1;
            if (i != 0x20) {
                crc |= (*arg0 >> bit) & 1;
            }
            crc ^= poly;
        }
        arg0++;
    }
    return crc;
}

