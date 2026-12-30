extern s32 gCartBaseAddress;
s32 get_dram_physical_address(s32);
s32 start_pi_dma(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
    if (*(vu32*)0xA4600010 & 3) { do {} while (*(vu32*)0xA4600010 & 3); }
    *(volatile s32*)0xA4600000=get_dram_physical_address(arg2);
    *(vu32*)0xA4600004=(gCartBaseAddress|arg1)&0x1FFFFFFF;
    switch(arg0) {
    case 0: *(volatile s32*)0xA460000C=arg3-1; break;
    case 1: *(volatile s32*)0xA4600008=arg3-1; break;
    default:return -1;
    }
    return 0;
}
