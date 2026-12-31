extern s32 is_camera_underwater(void);
extern s32 find_lowest_contact_category(void);
extern u32 gApproachPlaced;
/**
 * Selects the id for the current contact category: clears gApproachPlaced, returns the fixed
 * underwater id 0x138 when the water-depth gate passes, otherwise asks find_lowest_contact_category
 * for the category and maps it (0-18) to a fixed id in 0x110-0x120, returning -1 when there is no
 * contact category or for category 0 (categories 1 and 13 share the default mapping). Called through a
 * table; sibling of select_id_for_contact_category, which picks random pairs instead.
 */
s32 select_underwater_id_for_contact_category(void) {
    s32 category;
    gApproachPlaced = 0;
    if (is_camera_underwater()) return 0x138;
    category = (s16)find_lowest_contact_category();
    if (category == -1) return -1;
    switch (category) {
    case 15: return 0x11E;
    case 16: return 0x111;
    case 17: return 0x11A;
    case 3:
    case 18: return 0x120;
    case 2: return 0x11B;
    case 4: return 0x119;
    case 8: return 0x115;
    case 12: return 0x110;
    case 11: return 0x11D;
    case 6: return 0x113;
    case 7: return 0x116;
    case 14: return 0x118;
    case 5:
    case 9: return 0x114;
    case 10: return 0x117;
    case 0: return -1;
    case 1:
    case 13:
    default: return 0x112;
    }
}
