/* Controller Pak handle (same layout the other PFS functions use:
 * s32 queue/channel words, 32-byte device id at +0xC, stale-bank
 * flag at +0x65). */
typedef struct {
    s32 status;
    s32 mesgQueue;
    s32 channel;
    u8 id[0x20];
    u8 pad2C[0x39];
    u8 staleBank;
} Pfs802DECCC;

s32 __osPfsSelectBank(Pfs802DECCC *);
s32 osPfsRawRead(s32, s32, s32, u8 *);

/**
 * Checks that the Pak still in the slot is the one this handle was
 * opened for. If the bank is stale (+0x65), reselect it first. Then
 * read block 1 (one retry when the read itself fails) and compare
 * its 32-byte device id against the handle's id at +0xC. Returns 0
 * when they match, 2 when they differ, or the PFS error code from
 * the failing read/select.
 */
s32 __osCheckId(Pfs802DECCC *pfs) {
    u8 rawId[0x20];
    s32 result;
    s32 i;

    if (pfs->staleBank != 0) {
        pfs->staleBank = 0;
        result = __osPfsSelectBank(pfs);
        if (result != 0) return result;
    }
    result = osPfsRawRead(pfs->mesgQueue, pfs->channel, 1, rawId);
    if (result != 0) {
        if (result != 2) return result;
        result = osPfsRawRead(pfs->mesgQueue, pfs->channel, 1, rawId);
        if (result != 0) return result;
    }
    for (i = 0; i < 0x20; i++) {
        if (pfs->id[i] != rawId[i]) return 2;
    }
    return 0;
}
