s32 set_interrupt_mask(s32);

/**
 * Pushes player onto the front of the synth driver's player list
 * (head pointer at synth+0), copying the word at synth+0x20 into
 * player+0x10. Interrupts are masked around the update and the
 * previous mask state is restored afterwards.
 */
void alSynAddPlayer(void *synth, void *player) {
    s32 savedInterruptMask;

    savedInterruptMask = set_interrupt_mask(1);
    *(s32 *)((char *)player + 0x10) = (s32) *(s32 *)((char *)synth + 0x20);
    *(void **)((char *)player + 0) = (void *) *(void **)((char *)synth + 0);
    *(void **)((char *)synth + 0) = player;
    set_interrupt_mask(savedInterruptMask);
}
