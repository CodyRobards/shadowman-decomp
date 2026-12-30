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
} Pfs802DD030;

typedef struct {
    u32 repaired;
    u32 random;
    u32 serial_mid[2];
    u32 serial_low[2];
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
} PackId802DD030;

s32 osPfsRawRead(void *, s32, s32, void *);
void init_si_queue_and_wait(void);
void releasePadReadLock(void);
s32 check_pfs_status(void *, s32);
s32 osPfsChecker(Pfs802DD030 *);
s32 pfs_repair_id(Pfs802DD030 *, PackId802DD030 *, PackId802DD030 *);
s32 pfs_resync_id_blocks(Pfs802DD030 *, PackId802DD030 *);
void func_802DEC84(u16 *, u16 *, u16 *);
s32 __osPfsSelectBank(Pfs802DD030 *);

s32 func_802DD030(void *queue, Pfs802DD030 *pfs, s32 channel) {
    s32 k;
    s32 ret;
    u8 temp[32];
    PackId802DD030 newid;
    u16 sum;
    u16 isum;
    PackId802DD030 *id;

    init_si_queue_and_wait();
    ret = check_pfs_status(queue, channel);
    releasePadReadLock();
    if (ret != 0) {
        return ret;
    }
    pfs->queue = queue;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = 0;
    ret = __osPfsSelectBank(pfs);
    if (ret != 0) {
        return ret;
    }
    ret = osPfsRawRead(pfs->queue, pfs->channel, 1, temp);
    if (ret != 0) {
        return ret;
    }
    func_802DEC84((u16 *)temp, &sum, &isum);
    id = (PackId802DD030 *)temp;
    if (((PackId802DD030 *)temp)->checksum != sum || ((PackId802DD030 *)temp)->inverted_checksum != isum) {
        ret = pfs_resync_id_blocks(pfs, id);
        if (ret != 0) {
            return ret;
        }
    }
    if (!(id->deviceid & 1)) {
        ret = pfs_repair_id(pfs, id, &newid);
        if (ret != 0) {
            return ret;
        }
        id = &newid;
        if (!(newid.deviceid & 1)) {
            return 0xB;
        }
    }
    for (k = 0; k < 32; k++) {
        pfs->id[k] = ((u8 *)id)[k];
    }
    pfs->version = id->version;
    pfs->banks = id->banks;
    pfs->dir_size = 16;
    pfs->inode_table = 8;
    pfs->inode_start_page = pfs->banks * 2 + 3;
    pfs->minode_table = (pfs->banks + 1) * 8;
    pfs->dir_table = pfs->minode_table + pfs->banks * 8;
    ret = osPfsRawRead(pfs->queue, pfs->channel, 7, pfs->label);
    if (ret != 0) {
        return ret;
    }
    ret = osPfsChecker(pfs);
    pfs->status |= 1;
    return ret;
}
