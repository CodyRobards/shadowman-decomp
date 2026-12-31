/**
 * Computes the 5-bit CRC appended to a PFS page address (callers pass the address masked to 16 bits
 * and OR the result in below address<<5). Sixteen serial steps feed address bits 10 down to 0, then
 * zero bits, into an 8-bit state: each step shifts the state left, inserts the next input bit, and
 * XORs 0x15 in when the state's bit 4 was set; returns the low 5 bits.
 */
s32 pfs_address_crc(u32 address) {
    s32 updatedState;
    s32 crcState;
    s32 feedback;
    s32 iterationsLeft;
    u32 nextInputBit;
    u32 shiftedAddress;

    shiftedAddress = address;
    crcState = 0;
    iterationsLeft = 0xF;
    do {
        feedback = 0;
        if (crcState & 0x10) {
            feedback = 0x15;
        }
        nextInputBit = shiftedAddress >> 0xA;
        crcState = crcState * 2;
        shiftedAddress *= 2;
        updatedState = (((crcState) & 0xFF) | (nextInputBit & 1)) ^ feedback;
        crcState = updatedState;
        iterationsLeft -= 1;
    } while (0 <= iterationsLeft);
    return updatedState & 0x1F;
}
