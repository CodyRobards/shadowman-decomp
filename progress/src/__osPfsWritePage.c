typedef struct { char pad00[4]; int msgQueue; int channel; char pad0C[0x59]; char bank; } PfsBankState;
int __osPfsSelectBank(void *);
int osPfsRawWrite(int, int, int, int, int);

/**
 * Writes one 256-byte Controller Pak page for the PFS in the given bank: sets the Pak's current
 * bank, selects it, then writes the page's 8 blocks of data (stopping at the first failed block),
 * and finally restores bank 0. Called by __osPfsDeclearPage to store an inode page that links each
 * declared page to the next one in its bank. Does nothing if selecting the bank fails.
 */
void __osPfsWritePage(PfsBankState *pfs, int page, int data, char bank) {
    int blockIndex;
    pfs->bank = bank;
    if (__osPfsSelectBank(pfs) == 0) {
        blockIndex = 0;
        page = page * 8;
        do {
            if (osPfsRawWrite(pfs->msgQueue, pfs->channel, (page + blockIndex) & 0xFFFF, data, 0) != 0) break;
            blockIndex++;
        } while (blockIndex < 8);
        pfs->bank = 0;
        __osPfsSelectBank(pfs);
    }
}
