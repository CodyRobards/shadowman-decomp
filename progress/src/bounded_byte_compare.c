/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/**
 * Compares up to maxLength bytes of two buffers byte by byte (load_level_nodes uses it to check the
 * 4-byte node-file magic against the header). Returns the difference of the first mismatching bytes,
 * or 0 when a matching NUL byte is reached or the length is exhausted.
 */
s32 bounded_byte_compare(u8 *first, u8 *second, s32 maxLength) {
    u8 secondByte;
    s32 firstByte;
    s32 remaining;
    u8 *firstPos;
    u8 *secondPos;
    u8 firstByteRaw;

    firstPos = first;
    secondPos = second;
    remaining = maxLength;
    for (;;) {
        if (--remaining != -1) {
            firstByteRaw = *firstPos;
            firstPos += 1;
            firstByte = firstByteRaw & 0xFF;
            secondByte = *secondPos;
            secondPos += 1;
            if (firstByte != secondByte) {
                return firstByte - secondByte;
            }
            if (firstByte == 0) {
                /* Duplicate return node #5. Try simplifying control flow for better match */
                goto __shared_return_0;
            }
            continue;
        }
        break;
    }
    __shared_return_0:
    return 0;
}
