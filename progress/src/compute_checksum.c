/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

/**
 * Returns the checksum of a byte buffer: the sum (mod 2^32) of its first `length` bytes, or 0 for a
 * zero-length buffer. Used to verify unpacked chunks in unpack_chunk_checked and to write/verify the
 * save-game checksum (over 0x48D3 bytes) in save_game_data and load_game_data.
 */
u32 compute_checksum(u8 *data, u32 length) {
    u32 index;
    u32 checksum;
    u8 *cursor;

    index = 0;
    checksum = 0;
    if (length != 0) {
        cursor = data;
        do {
            cursor = data + index;
            index += 1;
            checksum += *cursor;
        } while (index < length);
    }
    return checksum;
}

