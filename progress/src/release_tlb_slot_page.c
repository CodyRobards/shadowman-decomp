extern void osUnmapTLB(s32);
s32 func_80107900(s32, s32, s32, s32, s32);
s32 set_tlb_entry(s32, s32, s32, s32, s32, s32);
s32 func_80107908(void);
s32 func_80107A60(s32, s32);
extern char gTlbPageManager[];
extern char D_80080000[];

/**
 * Releases a page node from its TLB slot: marks this page's half of the
 * slot entry absent (0xFF); if the partner half is absent too, unmaps
 * the whole TLB entry and invalidates the slot, otherwise rewrites the
 * entry mapping only the surviving half. The node's slot byte (+0xB)
 * is set to 0xFF; a node with no slot returns immediately.
 */
void release_tlb_slot_page(u8 *pageNode) {
    u8 *oddSlotEntry;
    u8 *oddSlotEntryCheck;
    u8 *evenSlotEntry;
    u8 *evenSlotEntryCheck;

    if (pageNode[0xB] == 0xFF) {
        return;
    }
    if (*(u16 *)(pageNode + 8) & 1) {
        oddSlotEntry = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
        oddSlotEntry[0x1583] = 0xFF;
        oddSlotEntryCheck = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
        if (oddSlotEntryCheck[0x1582] == 0xFF) {
            u8 *oddSlotEntryFinal;
            osUnmapTLB(pageNode[0xB]);
            oddSlotEntryFinal = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
            *(u16 *)(oddSlotEntryFinal + 0x1580) = 0xFFFF;
        } else {
            set_tlb_entry(pageNode[0xB], 0, *(u16 *)(oddSlotEntryCheck + 0x1580) << 12,
                          ((s32)(uintptr_t)D_80080000 & 0x3FFFFFF) + (oddSlotEntryCheck[0x1582] << 12), -1, 7);
        }
    } else {
        evenSlotEntry = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
        evenSlotEntry[0x1582] = 0xFF;
        evenSlotEntryCheck = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
        if (evenSlotEntryCheck[0x1583] == 0xFF) {
            u8 *evenSlotEntryFinal;
            osUnmapTLB(pageNode[0xB]);
            evenSlotEntryFinal = (u8 *)gTlbPageManager + pageNode[0xB] * 4;
            *(u16 *)(evenSlotEntryFinal + 0x1580) = 0xFFFF;
        } else {
            set_tlb_entry(pageNode[0xB], 0, *(u16 *)(evenSlotEntryCheck + 0x1580) << 12, -1,
                          ((s32)(uintptr_t)D_80080000 & 0x3FFFFFF) + (evenSlotEntryCheck[0x1583] << 12), 7);
        }
    }
    pageNode[0xB] = 0xFF;
}
