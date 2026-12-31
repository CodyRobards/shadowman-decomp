typedef struct { s32 pad0; s32 msgQueue; s32 channel; char pad[0x59]; u8 bank; } A;
s32 osPfsRawWrite(s32, s32, s32, u8 *, s32);

/**
 * Selects the PFS bank held in the pak state (byte at +0x65): fills a
 * 32-byte buffer with that bank byte and raw-writes it to block 0x400
 * (the bank-select register) on the pak's channel. Callers such as
 * __osPfsWritePage set pfs->bank first, write their page, then select
 * bank 0 again to restore the default bank.
 */
void __osPfsSelectBank(A *pfs) {
    u8 bankFill[32];
    s32 i;

    for (i = 0; i < 32; i++) {
        bankFill[i] = pfs->bank;
    }
    osPfsRawWrite(pfs->msgQueue, pfs->channel, 0x400, bankFill, 0);
}
