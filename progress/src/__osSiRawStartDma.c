/* identical to __osSiRawStartDma in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to func_8029C638 in South Park (local match library) (matched), with its names changed by decompdecomp */
s32 si_is_busy(void) ;
                                                  
 

extern s32 D_800F62E0;
s32 func_8029DDA0(void *, s32, s32);

void func_8029C610(void) ;
                                     
 

extern s32 D_00102530;
extern s32 D_00102534;
s32 audio_assert_noop(void *, void *, s32);
s32 get_dram_physical_address(s32);
s32 invalidate_dcache(s32, s32);
s32 invalidate_cache_range(s32, s32);

/* Starts a raw SI DMA of 64 bytes between DRAM and the PIF (direction 0: PIF to RAM, 1: RAM to PIF). Fails with -1 while the SI is busy. */ s32 __osSiRawStartDma(s32 direction, s32 dramAddr) {
    if (dramAddr & 3) {
        audio_assert_noop(&D_00102530, &D_00102534, 0x37);
    }
    if (si_is_busy() != 0) {
        return -1;
    }
    if (direction == 1) {
        invalidate_cache_range(dramAddr, 0x40);
    }
    *(volatile s32 *)0xA4800000 = get_dram_physical_address(dramAddr);
    if (direction == 0) {
        *(volatile s32 *)0xA4800004 = 0x1FC007C0;
    } else {
        *(volatile s32 *)0xA4800010 = 0x1FC007C0;
    }
    if (direction == 0) {
        invalidate_dcache(dramAddr, 0x40);
    }
    return 0;
}

extern s32 D_800B3A80;
extern s32 D_800F62D8;
s32 func_8029D588(void *, void *, s32);
s32 func_8029DC78(void *, void *, s32);

void func_8029C5A4(void) ;
             

                          
                       
                                                            
                                         
     
                                         
 
