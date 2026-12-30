extern s32 gCartBaseAddress;
s32 get_dram_physical_address(s32);
/**
 * Starts a PI DMA transfer between DRAM and the cartridge. It spins while the PI status register
 * (0xA4600010) reports busy, writes the physical DRAM address to PI_DRAM_ADDR (0xA4600000) and the
 * masked cartridge address (gCartBaseAddress | cartAddress) to PI_CART_ADDR (0xA4600004), then writes
 * size-1 to PI_WR_LEN (0xA460000C) for direction 0 or PI_RD_LEN (0xA4600008) for direction 1. Returns
 * 0, or -1 for any other direction (after the address registers were already written).
 */
s32 start_pi_dma(s32 direction,s32 cartAddress,s32 dramAddress,s32 size) {
    if (*(vu32*)0xA4600010 & 3) { do {} while (*(vu32*)0xA4600010 & 3); }
    *(volatile s32*)0xA4600000=get_dram_physical_address(dramAddress);
    *(vu32*)0xA4600004=(gCartBaseAddress|cartAddress)&0x1FFFFFFF;
    switch(direction) {
    case 0: *(volatile s32*)0xA460000C=size-1; break;
    case 1: *(volatile s32*)0xA4600008=size-1; break;
    default:return -1;
    }
    return 0;
}
