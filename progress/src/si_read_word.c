/* identical to si_read_word in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in si_read_word in V-RALLY-PAL (matched), with its names changed by decompdecomp */
extern char D_00102580[];
extern char D_00102584[];

void audio_assert_noop(char *, char *, s32);
s32 si_is_busy(void);

/* Reads one 32-bit word from a physical address through the uncached segment, once the
 * serial interface is idle. Returns 0 and stores the word in *out, or -1 if the SI is busy.
 * The address must be word aligned and out must not be NULL (checked with the assert calls). */
/**
 * Reads one 32-bit word from a physical address through the uncached segment, once the serial
 * interface is idle. Returns 0 and stores the word in *out, or -1 if the SI is busy (si_is_busy). The
 * address must be word aligned and out must not be NULL (checked with the assert calls). Callers spin
 * on it while it returns -1, e.g. to poll the SI registers at boot.
 */
s32 si_read_word(s32 physicalAddress, s32 *out) {
    s32 word;

    if (physicalAddress & 3) {
        audio_assert_noop(D_00102580, D_00102584, 0x33);
    }
    if (out == NULL) {
        audio_assert_noop(D_00102580, D_00102584, 0x34);
    }
    if (si_is_busy() != 0) {
        return -1;
    }
    word = *(s32 *)(uintptr_t)(physicalAddress | 0xA0000000);
    *out = word;
    return 0;
}

