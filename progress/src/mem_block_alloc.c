/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 mem_block_alloc_aligned();

/**
 * Allocates a tracked heap block of `size` bytes aligned to 1 << alignShift by forwarding to
 * mem_block_alloc_aligned with flags 0 (`unused` is passed through and ignored there), returning the
 * block address. A zero size or a zero alignment shift returns 0 without allocating. The tracked,
 * non-zeroing counterpart of alloc_zeroed_block and mem_block_alloc_zeroed; reached through a pointer/table
 * rather than a direct call.
 */
s32 mem_block_alloc(s32 size, s32 alignShift, s32 unused) {
    if ((alignShift == 0) || (size == 0)) {
        return 0;
    }
    return mem_block_alloc_aligned(size, alignShift, unused, 0);
}
