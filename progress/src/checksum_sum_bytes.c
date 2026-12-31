/**
 * Returns a simple 16-bit bytewise checksum: adds each of the first length bytes into a running sum,
 * masking to 16 bits after every addition. Used by the controller pak code (__osPfsICsum) to checksum
 * pak file data.
 */
u16 checksum_sum_bytes(u8 *data, s32 length) {
    int sum;
    s32 i;
    for (i = sum = 0; i < length; i++) {
        sum += *data++;
        sum &= 0xFFFF;
    }
    return sum;
}

