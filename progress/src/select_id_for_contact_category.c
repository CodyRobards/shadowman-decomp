s32 is_camera_underwater(void); s32 random_next(void); s32 find_lowest_contact_category(void);
/**
 * Called through a table, with no direct callers. If the gate check passes it returns one of two ids
 * (0x10B/0x10C) at random; otherwise it asks the contact scan for the current category and maps it to
 * a fixed id, or to one of a random pair for several categories, returning -1 when the scan finds no
 * category (and for category 4).
 */
s32 select_id_for_contact_category(void) {
    s32 category;
    if (is_camera_underwater() != 0) return (s16)(random_next() % 2 + 0x10B);
    category = (s16)find_lowest_contact_category();
    if (category == -1) return -1;
    switch (category) {
    case 3: return 0x143;
    case 15: return 0x13B;
    case 16: return 0xF9;
    case 17: return 0x128;
    case 18: return (s16)(random_next() % 2 + 0xFE);
    case 2: return (s16)(random_next() % 2 + 0x12A);
    case 4: return -1;
    case 8: return (s16)(random_next() % 2 + 0x107);
    case 12: return 0xF6;
    case 11: return 0x134;
    case 6: return (s16)(random_next() % 2 + 0x101);
    case 7: return 0x109;
    case 14: return 0x126;
    case 5: case 9: return 0x105;
    case 10: return (s16)(random_next() % 2 + 0x122);
    case 0: case 1: case 13:
    default: return (s16)(random_next() % 2 + 0xFC);
    }
}
