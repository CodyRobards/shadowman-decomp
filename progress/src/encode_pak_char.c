/**
 * Encodes one save-file name character into the Pak character set: digits '0'-'9' become 0x10-0x19,
 * uppercase 'A'-'Z' become 0x1A-0x33, space and the listed punctuation become 0x0F and 0x34-0x41, NUL
 * stays 0, and any other character is returned incremented by one. Used when encoding Pak save names.
 */
u8 encode_pak_char(u8 character) {
    if ((u8)(character - 0x30) < 0xA) {
        return character + 0xE0;
    }
    if ((u8)(character - 0x41) < 0x1A) {
        return character + 0xD9;
    }
    switch (character) {
    case 0x00: return 0;
    case 0x20: return 0xF;
    case 0x21: return 0x34;
    case 0x22: return 0x35;
    case 0x23: return 0x36;
    case 0x27: return 0x37;
    case 0x2A: return 0x38;
    case 0x2B: return 0x39;
    case 0x2C: return 0x3A;
    case 0x2D: return 0x3B;
    case 0x2E: return 0x3C;
    case 0x2F: return 0x3D;
    case 0x3A: return 0x3E;
    case 0x3D: return 0x3F;
    case 0x3F: return 0x40;
    case 0x40: return 0x41;
    }
    character++;
}
