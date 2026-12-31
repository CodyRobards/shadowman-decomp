/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 memBlockAllocAligned();

/**
 * Allocates a tracked heap block of `size` bytes aligned to 1 << alignShift by forwarding to
 * memBlockAllocAligned with flags 0 (`unused` is passed through and ignored there), returning the
 * block address. A zero size or a zero alignment shift returns 0 without allocating. The tracked,
 * non-zeroing counterpart of allocZeroedBlock and memBlockAllocZeroed; reached through a pointer/table
 * rather than a direct call.
 */
s32 memBlockAlloc(s32 size, s32 alignShift, s32 unused) {
    if ((alignShift == 0) || (size == 0)) {
        return 0;
    }
    return memBlockAllocAligned(size, alignShift, unused, 0);
}
