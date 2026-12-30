s32 get_dram_physical_address();
s32 audio_assert_noop();
s32 sp_dma_busy();
extern char D_00102550[];
extern char D_00102554[];
extern vs32 D_A4040000;

/**
 * Starts an SP DMA between DRAM and SP memory: asserts (via the no-op audio_assert_noop) if the SP
 * address, DRAM address or length is not 8-byte aligned, returns -1 without starting if the SP DMA is
 * busy, otherwise programs the SP DMA registers at 0xA4040000 (SP address, physical DRAM address, and
 * length-1 into the read-length register for DRAM-to-SP transfers or the write-length register for
 * SP-to-DRAM) and returns 0.
 */
s32 sp_dma_transfer(s32 dramToSp, s32 spAddress, s32 dramAddress, s32 length) {
    if (spAddress & 7) {
        audio_assert_noop(D_00102550, D_00102554, 0x3A);
    }
    if (dramAddress & 7) {
        audio_assert_noop(D_00102550, D_00102554, 0x3B);
    }
    if (length & 7) {
        audio_assert_noop(D_00102550, D_00102554, 0x3C);
    }
    if (sp_dma_busy() != 0) {
        return -1;
    }
    *(vs32 *)0xA4040000 = spAddress;
    *(vs32 *)0xA4040004 = get_dram_physical_address(dramAddress);
    if (dramToSp == 0) {
        *(vs32 *)0xA404000C = length - 1;
    } else {
        *(vs32 *)0xA4040008 = length - 1;
    }
    return 0;
}

