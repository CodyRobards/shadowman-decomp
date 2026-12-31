typedef struct { u8 pad[3]; u8 flags; u8 rest[0x1C]; } Ent;
extern Ent gMenuEntries[];
extern s8 menuActorEntry[];

/**
 * Unequips an equip slot: if menuActorEntry[equipSlot] holds a menu entry, clears that entry's equip
 * bit (0x10 for slot 0, 0x20 for slot 1) in gMenuEntries, sets bit 3 (available again), and frees the
 * slot by setting menuActorEntry[equipSlot] to -1. The inverse of the equip path in
 * activate_selected_menu_entry; called from handle_menu_grid_input when both slots are cleared.
 */
void unequip_menu_entry(s32 equipSlot) {
    s32 equipBit;
    if (menuActorEntry[equipSlot] != -1) {
        equipBit = 0x20;
        if (equipSlot == 0) {
            equipBit = 0x10;
        }
        gMenuEntries[menuActorEntry[equipSlot]].flags &= ~equipBit;
        gMenuEntries[menuActorEntry[equipSlot]].flags |= 8;
        menuActorEntry[equipSlot] = -1;
    }
}

