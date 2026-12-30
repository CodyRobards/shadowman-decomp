typedef struct {
    s32 unused00;
    s32 queue;
    s32 channel;
    u8 pad08[0x4A];
    u16 inodePageBase;
    u16 pad58;
    u16 inodeBackupPageBase;
    u8 pad5C[4];
    s32 bank0InodeWord;
    u8 pad64;
    u8 bank;
} PfsCard;

s32 __osPfsSelectBank(PfsCard *);
s32 osPfsRawRead(s32, s32, s32, u8 *);
s32 osPfsRawWrite(s32, s32, s32, u8 *, s32);

static inline s32 checksum16(u8 *data, s32 length) {
    s32 byteIndex, checksum;
    for (byteIndex = checksum = 0; byteIndex < length; byteIndex++) {
        checksum += *data++;
        checksum &= 0xFFFF;
    }
    return checksum;
}

/**
 * Read or write one 256-byte PFS inode-table bank (8 pages of 32 bytes).
 * writeMode 1 stores buffer byte 1 as the low byte of the 16-bit checksum
 * over the table (from checksumStart on) and writes both the primary pages
 * at inodePageBase and the backup pages at inodeBackupPageBase. Otherwise
 * it reads the primary copy, verifies that checksum byte, and on mismatch
 * reads the backup copy: if the backup checks out it restores the primary
 * from it, otherwise it returns 3. A nonzero bank byte forces the card's
 * bank to be reselected first. Returns 0 on success or the raw card error.
 */
s32 __osPfsRWInode(PfsCard *pfs, u8 *inodeTable, u8 writeMode, u8 bank) {
    s32 page;
    s32 checksumStart;
    s32 status;
    s32 checksum;
    u8 *pagePtr;

    if (pfs->bank != 0) {
        pfs->bank = 0;
        status = __osPfsSelectBank(pfs);
        if (status != 0) return status;
    }
    checksumStart = 1;
    if (bank == 0) checksumStart = pfs->bank0InodeWord;
    if (writeMode == 1) {
        inodeTable[1] = checksum16(inodeTable + checksumStart * 2, (0x80 - checksumStart) * 2);
    }
    pagePtr = inodeTable;
    for (page = 0; page < 8; page++) {
        pagePtr = inodeTable + (page << 5);
        if (writeMode == 1) {
            osPfsRawWrite(pfs->queue, pfs->channel, (pfs->inodePageBase + bank * 8 + page) & 0xFFFF, pagePtr, 0);
            status = osPfsRawWrite(pfs->queue, pfs->channel, (pfs->inodeBackupPageBase + bank * 8 + page) & 0xFFFF, pagePtr, 0);
        } else {
            status = osPfsRawRead(pfs->queue, pfs->channel, (pfs->inodePageBase + bank * 8 + page) & 0xFFFF, pagePtr);
        }
        if (status != 0) return status;
    }
    if (writeMode != 0) return 0;
    {
        s32 calcChecksum = 0;
        u8 *checkPtr = (u8 *)(checksumStart * 2 + (s32)inodeTable);
        s32 checkLength = (0x80 - checksumStart) * 2;
        s32 byteIndex;
        for (byteIndex = calcChecksum; byteIndex < checkLength; byteIndex++) {
            calcChecksum += *checkPtr++;
            calcChecksum &= 0xFFFF;
        }
        checksum = calcChecksum;
    }
    if ((checksum & 0xFF) != inodeTable[1]) {
        for (page = 0; page < 8; page++) {
            osPfsRawRead(pfs->queue, pfs->channel, (pfs->inodeBackupPageBase + bank * 8 + page) & 0xFFFF, inodeTable + page * 0x20);
        }
        if ((checksum & 0xFF) != inodeTable[1]) {
            return 3;
        }
        for (page = 0; page < 8; page++) {
            osPfsRawWrite(pfs->queue, pfs->channel, (pfs->inodePageBase + bank * 8 + page) & 0xFFFF, inodeTable + page * 0x20, 0);
        }
        return 0;
    }
    for (page = 0; page < 8; page++) {
        osPfsRawWrite(pfs->queue, pfs->channel, (pfs->inodeBackupPageBase + bank * 8 + page) & 0xFFFF, inodeTable + page * 0x20, 0);
    }
    return 0;
}
