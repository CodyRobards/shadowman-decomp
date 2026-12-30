typedef struct {
    u32 repaired;
    u32 random;
    u64 serial_mid;
    u64 serial_low;
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
} PfsId;

typedef struct {
    s32 status;
    void *queue;
    s32 channel;
    u8 id[32];
    u8 label[32];
    s32 version;
    s32 dir_size;
    s32 inode_table;
    s32 minode_table;
    s32 dir_table;
    s32 inode_start_page;
    u8 banks;
    u8 activebank;
} Pfs802DE788;

s32 osPfsRawRead(void *, s32, u16, u8 *);
s32 pfs_repair_id(Pfs802DE788 *, PfsId *, PfsId *);
s32 pfs_resync_id_blocks(Pfs802DE788 *, PfsId *);
s32 __osPfsSelectBank(Pfs802DE788 *);

static inline void compute_id_checksums(u16 *data, u16 *csum, u16 *icsum) {
    u16 word;
    u32 offset;

    *csum = *icsum = 0;
    for (offset = 0; offset < 28; offset += 2) {
        word = *(u16 *)((u8 *)data + offset);
        *csum += word;
        *icsum += ~word;
    }
}

/**
 * Reads and validates the Controller Pak's ID block (block 1): selects
 * bank 0 if needed, reads the block, and checks its checksum pair. If the
 * checksums fail it tries to resync the ID from the backup blocks
 * (error 10 from pfs_resync_id_blocks means none was valid, so it repairs
 * the ID from scratch instead). It also repairs the ID when device bit 0
 * is clear, returning error 11 if a repair still leaves it clear. On
 * success it copies the ID into the PFS state, derives the directory /
 * inode table layout from the bank count, reads the pak label (block 7),
 * and returns 0; any failure returns the underlying PFS error code.
 */
s32 __osGetId(Pfs802DE788 *pfs) {
    u8 rawId[32];
    PfsId repairedId;
    u16 checksum;
    u16 invertedChecksum;
    PfsId *currentId;
    s32 result;
    s32 byteIndex;

    if (pfs->activebank != 0) {
        pfs->activebank = 0;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }
    result = osPfsRawRead(pfs->queue, pfs->channel, 1, rawId);
    if (result != 0) {
        return result;
    }
    compute_id_checksums((u16 *)rawId, &checksum, &invertedChecksum);
    currentId = (PfsId *)rawId;
    if (((PfsId *)rawId)->checksum != checksum || ((PfsId *)rawId)->inverted_checksum != invertedChecksum) {
        result = pfs_resync_id_blocks(pfs, currentId);
        if (result == 10) {
            result = pfs_repair_id(pfs, currentId, &repairedId);
            if (result != 0) {
                return result;
            }
            currentId = &repairedId;
        } else if (result != 0) {
            return result;
        }
    }
    if (!(currentId->deviceid & 1)) {
        result = pfs_repair_id(pfs, currentId, &repairedId);
        if (result != 0) {
            return result;
        }
        currentId = &repairedId;
        if (!(repairedId.deviceid & 1)) {
            return 11;
        }
    }
    for (byteIndex = 0; byteIndex < 32; byteIndex++) {
        pfs->id[byteIndex] = ((u8 *)currentId)[byteIndex];
    }
    pfs->version = currentId->version;
    pfs->banks = currentId->banks;
    pfs->dir_size = 16;
    pfs->inode_table = 8;
    pfs->inode_start_page = pfs->banks * 2 + 3;
    pfs->minode_table = (pfs->banks + 1) * 8;
    pfs->dir_table = pfs->minode_table + pfs->banks * 8;
    result = osPfsRawRead(pfs->queue, pfs->channel, 7, pfs->label);
    if (result != 0) {
        return result;
    }
    return 0;
}
