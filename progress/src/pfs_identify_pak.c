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
} PackId_802DE000;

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
} Pfs_802DE000;

s32 osPfsRawRead(void *, s32, u16, u8 *);
s32 pfs_repair_id(Pfs_802DE000 *, PackId_802DE000 *, PackId_802DE000 *);
s32 pfs_resync_id_blocks(Pfs_802DE000 *, PackId_802DE000 *);
s32 __osPfsSelectBank(Pfs_802DE000 *);
void pfs_compute_checksum_pair(u16 *, u16 *, u16 *);

/**
 * Identifies the Controller Pak in bank 0: reads ID page 1, resyncs damaged ID blocks (repairing the
 * ID if resync fails with error 10), repairs the ID if its device bit is clear, copies the ID into the
 * PFS state, derives the directory/inode table layout from the bank count, and reads the label from
 * page 7. Returns 0 on success or a PFS error code.
 */
s32 pfs_identify_pak(Pfs_802DE000 *pfs) {
    u8 idPage[32];
    PackId_802DE000 repairedId;
    u16 calcChecksum;
    u16 calcInvertedChecksum;
    PackId_802DE000 *id;
    s32 result;
    s32 idx;

    if (pfs->activebank != 0) {
        pfs->activebank = 0;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }
    result = osPfsRawRead(pfs->queue, pfs->channel, 1, idPage);
    if (result != 0) {
        return result;
    }
    pfs_compute_checksum_pair((u16 *)idPage, &calcChecksum, &calcInvertedChecksum);
    id = (PackId_802DE000 *)idPage;
    if (((PackId_802DE000 *)idPage)->checksum != calcChecksum || ((PackId_802DE000 *)idPage)->inverted_checksum != calcInvertedChecksum) {
        result = pfs_resync_id_blocks(pfs, id);
        if (result == 10) {
            result = pfs_repair_id(pfs, id, &repairedId);
            if (result != 0) {
                return result;
            }
            id = &repairedId;
        } else if (result != 0) {
            return result;
        }
    }
    if (!(id->deviceid & 1)) {
        result = pfs_repair_id(pfs, id, &repairedId);
        if (result != 0) {
            return result;
        }
        id = &repairedId;
        if (!(repairedId.deviceid & 1)) {
            return 11;
        }
    }
    for (idx = 0; idx < 32; idx++) {
        pfs->id[idx] = ((u8 *)id)[idx];
    }
    pfs->version = id->version;
    pfs->banks = id->banks;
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

