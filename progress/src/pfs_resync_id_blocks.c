s32 osPfsRawRead(s32, s32, u16, u16 *);
s32 osPfsRawWrite(s32, s32, u16, u16 *, s32);
s32 __osPfsSelectBank(void *);

static inline void checksum_802DE618(u16 *data, u16 *sum, u16 *inv) {
    u32 i;
    u16 v;

    *inv = 0;
    *sum = 0;
    for (i = 0; i < 0x1C; i += 2) {
        v = *(u16 *)((u8 *)data + i);
        *sum += v;
        *inv += ~v;
    }
}

/**
 * Resynchronises a Controller Pak's ID blocks: if the bank is stale it reselects it, reads ID blocks
 * 3, 4 and 6 until one passes its checksum, then rewrites the other ID blocks from the valid copy.
 * Returns an OS PFS error code, or 0xA when no candidate block validates.
 */
s32 pfs_resync_id_blocks(u8 *pfs, u16 *idBlock) {
    u16 ids[4];
    u16 sum;
    u16 inv;
    s32 result;
    s32 i;
    s32 j;

    if (pfs[0x65] != 0) {
        pfs[0x65] = 0;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }
    ids[0] = 1;
    ids[1] = 3;
    ids[2] = 4;
    ids[3] = 6;
    for (i = 1; i < 4; i++) {
        result = osPfsRawRead(*(s32 *)(pfs + 4), *(s32 *)(pfs + 8), ids[i], idBlock);
        if (result != 0) {
            return result;
        }
        checksum_802DE618(idBlock, &sum, &inv);
        if (idBlock[14] == sum && idBlock[15] == inv) {
            break;
        }
    }
    if (i == 4) {
        return 0xA;
    }
    for (j = 0; j < 4; j++) {
        if (j != i) {
            result = osPfsRawWrite(*(s32 *)(pfs + 4), *(s32 *)(pfs + 8), ids[j], idBlock, 1);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
