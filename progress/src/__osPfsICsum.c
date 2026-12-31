s32 osPfsRawRead(s32, s32, u16, s32 *);
s32 checksum_sum_bytes(s32 *, s32);
s32 __osPfsSelectBank(void *);

/**
 * Computes a Controller Pak inode checksum: selects the bank given in bank, reads the eight 32-byte
 * blocks starting at startPage via osPfsRawRead, and adds each block's byte sum into *checksum. Clears
 * the bank byte (pfs+0x65) and reselects bank 0 on exit or error. Returns 0 on success or the Pak
 * error code; called by pfs_free_inode_chain.
 */
s32 __osPfsICsum(void *pfs, u8 startPage, u16 *checksum, s8 bank) {
    s32 block[8];
    s32 blockIndex;
    s32 result;

    *(s8 *)((char *)pfs + 0x65) = bank;
    result = __osPfsSelectBank(pfs);
    if (result != 0) {
        return result;
    }
    for (blockIndex = 0; blockIndex < 8; blockIndex++) {
        result = osPfsRawRead(*(s32 *)((char *)pfs + 4), *(s32 *)((char *)pfs + 8), ((startPage & 0xFF) * 8) + blockIndex, block);
        if (result != 0) {
            *(s8 *)((char *)pfs + 0x65) = 0;
            __osPfsSelectBank(pfs);
            return result;
        }
        *checksum += checksum_sum_bytes(block, 0x20);
    }
    *(s8 *)((char *)pfs + 0x65) = 0;
    return __osPfsSelectBank(pfs);
}

