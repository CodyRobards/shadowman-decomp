/**
 * Converts one internal save-name character code to its ASCII character: codes 0x10-0x19 become
 * '0'-'9', 0x1A-0x33 become 'A'-'Z', 0x0F/0x34-0x41 become the punctuation/space set, and 0 becomes
 * NUL. Returns 0xFF for codes with no ASCII equivalent; build_save_entry_name treats that as an
 * unmappable name (fallback text) and find_unused_save_name_char uses it to pick a free entry name.
 */
u8 convert_save_name_char(u8 nameCode) {
    if ((u8)(nameCode - 0x10) < 0xA) {
        return nameCode + 0x20;
    }
    if ((u8)(nameCode - 0x1A) < 0x1A) {
        return nameCode + 0x27;
    }
    switch (nameCode) {
    case 0x00: return 0;
    case 0x0F: return 0x20;
    case 0x34: return 0x21;
    case 0x35: return 0x22;
    case 0x36: return 0x23;
    case 0x37: return 0x27;
    case 0x38: return 0x2A;
    case 0x39: return 0x2B;
    case 0x3A: return 0x2C;
    case 0x3B: return 0x2D;
    case 0x3C: return 0x2E;
    case 0x3D: return 0x2F;
    case 0x3E: return 0x3A;
    case 0x3F: return 0x3D;
    case 0x40: return 0x3F;
    case 0x41: return 0x40;
    }
    return 0xFF;
}

