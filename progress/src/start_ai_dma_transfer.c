s32 ai_fifo_full(void);
s32 get_dram_physical_address(s32);
extern u8 gAiHardwareBugFlag;
extern volatile u32 D_A4500000;

/**
 * Libultra osAiSetNextBuffer: queue the next audio buffer for AI DMA playback. Applies the hardware
 * workaround flag (subtract 0x2000 from the address when set, then set it when the buffer end is
 * 0x2000-aligned), returns -1 if the AI FIFO is full, otherwise writes the physical DRAM address and
 * length to the AI registers and returns 0.
 */
s32 start_ai_dma_transfer(s32 address, u32 length)
{
    s32 dmaAddress = address;
    u8 *hardwareBugFlag = &gAiHardwareBugFlag;

    if (*hardwareBugFlag)
        dmaAddress -= 0x2000;
    if (((address + length) & 0x1FFF) == 0)
        *hardwareBugFlag = 1;
    else
        *hardwareBugFlag = 0;

    if (ai_fifo_full())
        return -1;
    *(volatile u32 *)0xA4500000 = get_dram_physical_address(dmaAddress);
    *(volatile u32 *)0xA4500004 = length;
    return 0;
}
