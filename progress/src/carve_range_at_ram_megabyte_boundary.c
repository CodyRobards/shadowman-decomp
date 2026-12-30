extern u32 gRamSize;
s32 carve_range_from_heap_block(s32, s32, s32);
s32 func_8022D48C(void);

/**
 * Carves a rangeSize-byte range out of the heap near a 1 MiB RAM boundary (64 KiB before a boundary,
 * or 64 KiB after one), skipping the megabyte containing excludedAddress, and stops at the first range
 * actually carved. The carved start address is left in $v0 as this function's return value for its
 * caller, which calls it twice to reserve two ranges; it returns 0 when no tried range lies inside a
 * heap block.
 */
void carve_range_at_ram_megabyte_boundary(s32 rangeSize, u32 excludedAddress) {
    s32 megabyteIndex;
    s32 megabyteBase;
    s32 excludedMegabyte;
    s32 topMegabyte;

    topMegabyte = gRamSize >> 20;
    if (excludedAddress != 0) {
        excludedMegabyte = (excludedAddress >> 20) & 0x7FF;
    } else {
        excludedMegabyte = -2;
    }
    for (megabyteIndex = 0; megabyteIndex <= topMegabyte; megabyteIndex++) {
        if (megabyteIndex == excludedMegabyte) {
            continue;
        }
        megabyteBase = (megabyteIndex << 20) + 0x80000000;
        if (megabyteIndex != 0 && (megabyteIndex - 1) != excludedMegabyte) {
            if (carve_range_from_heap_block(megabyteBase - rangeSize + 0xFFFF0000, rangeSize, 0) != 0) {
                return;
            }
        }
        if (megabyteIndex < topMegabyte) {
            if (carve_range_from_heap_block(megabyteBase | 0x10000, rangeSize, 0) != 0) {
                return;
            }
        }
    }
}

