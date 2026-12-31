/* identical to osSpTaskStartGo in TWINE (local match library) (matched), with its names changed by decompdecomp */
/* identical to osSpTaskStartGo in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
s32 sp_dma_busy(void);
void sp_write_status(u32 value);

/* Starts the RSP: waits until it is no longer halted or busy, then writes 0x125 to SP_STATUS. */
/**
 * Starts the RSP: waits until it is no longer halted or busy, then writes 0x125 to SP_STATUS. Called
 * when kicking off the next graphics/audio task.
 */
void osSpTaskStartGo(void) {
    do {

    } while (sp_dma_busy() != 0);
    sp_write_status(0x125);
}

