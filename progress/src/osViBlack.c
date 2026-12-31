/* identical to osViBlack in TWINE (local match library) (matched), with its names changed by decompdecomp */
/* identical to osViBlack in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
s32 __osDisableInt(s32 a0);
void __osRestoreInt(s32 a0);
extern u16 *gOsViContext;

/* Turns the VI blank bit (0x20 in the VI control word at gOsViContext) on when
 * active is non-zero, off otherwise. Interrupts are disabled around the update. */
/**
 * Turns the VI blank bit (0x20 in the VI control word at gOsViContext) on when active is non-zero, off
 * otherwise, with interrupts disabled around the update.
 */
void osViBlack(s32 active)
{
    s32 savedInterrupts;
    u16 *viControl;

    savedInterrupts = __osDisableInt(active);
    if (active & 0xFF) {
        viControl = gOsViContext;
        *viControl = *viControl | 0x20;
    } else {
        viControl = gOsViContext;
        *viControl = *viControl & 0xFFDF;
    }
    __osRestoreInt(savedInterrupts);
}

