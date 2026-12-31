extern void __osDisableInt(void);
extern void osViBlack(s32);
extern s32 D_80300000;

/**
 * Restart path for the exception handler (handle_unexpected_exception): blacks the screen for a
 * million iterations, disables interrupts, then copies 0x4000 words (64 KB) of boot code from
 * cartridge ROM at 0xB0001000 into RDRAM at 0x80300000, waiting for the PI DMA status register
 * (0xA4600010) to idle before each word, and finally jumps to the reloaded boot code at 0x80300000.
 */
void reload_boot_code_and_restart(void) {
    s32 *romSource;
    s32 *ramDest;
    s32 word;
    s32 delayCount;
    s32 copyCount;
    volatile s32 *piStatus;
    

    delayCount = 0;
    do {
        osViBlack(1);
        delayCount += 1;
    } while (delayCount < 0xF4240);
    copyCount = 0;
    __osDisableInt();
    romSource = (s32 *)0xB0001000;
    ramDest = (s32 *)0x80300000;
    piStatus = (volatile s32 *)0xA4600010;
    do {
        while (*piStatus & 3) {}
        word = *romSource;
        romSource += 1;
        copyCount += 1;
        *ramDest = word;
        ramDest += 1;
    } while (copyCount < 0x4000);
    __asm__("lui $4, 0x8030\n\tjalr $4\n\tnop");
}
