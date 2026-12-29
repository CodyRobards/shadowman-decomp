typedef struct { s32 status; void *queue; s32 channel; u8 id[32]; u8 label[32]; s32 version; s32 dir_size; s32 inode_table; s32 minode_table; s32 dir_table; s32 inode_start_page; u8 banks; u8 activebank; } Pfs;
typedef struct { u32 ramarray[15]; u32 pifstatus; } PifRam;
typedef struct { u8 dummy; u8 txsize; u8 rxsize; u8 cmd; u16 address; u8 data[32]; u8 datacrc; } RamReadFormat;
extern s32 motorDataReady[4];
extern PifRam motorOffPifRam[4];
extern PifRam motorOnPifRam[4];
extern u8 motorOnData[32];
extern u8 D_8004F060[32];
u8 pfs_address_crc(u16);
s32 pfs_raw_write(void *, s32, u16, u8 *, s32);
s32 pfs_raw_read(void *, s32, u16, u8 *);

static __inline__ void makeMotorData(s32 channel, u16 address, u8 *buffer, PifRam *mdata) {
    u8 *ptr = (u8 *) mdata->ramarray;
    RamReadFormat ramreadformat;
    s32 i;

    for (i = 0; i < 15; i++) {
        mdata->ramarray[i] = 0;
    }
    mdata->pifstatus = 1;
    ramreadformat.dummy = 0xFF;
    ramreadformat.txsize = 35;
    ramreadformat.rxsize = 1;
    ramreadformat.cmd = 3;
    ramreadformat.address = (address << 5) | pfs_address_crc(address);
    ramreadformat.datacrc = 0xFF;
    for (i = 0; i < 32; i++) {
        ramreadformat.data[i] = *buffer++;
    }
    if (channel != 0) {
        for (i = 0; i < channel; i++) {
            *ptr++ = 0;
        }
    }
    *(RamReadFormat *) ptr = ramreadformat;
    ptr += sizeof(RamReadFormat);
    ptr[0] = 0xFE;
}

s32 pfs_init_pak(void *mq, Pfs *pfs, s32 channel) {
    s32 i;
    s32 ret;
    u8 temp[32];

    pfs->queue = mq;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = 128;
    for (i = 0; i < 32; i++) {
        temp[i] = 254;
    }
    ret = pfs_raw_write(mq, channel, 0x400, temp, 0);
    if (ret == 2) {
        ret = pfs_raw_write(mq, channel, 0x400, temp, 0);
    }
    if (ret != 0) {
        return ret;
    }
    ret = pfs_raw_read(mq, channel, 0x400, temp);
    if (ret == 2) {
        ret = 4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] == 254) {
        return 11;
    }
    for (i = 0; i < 32; i++) {
        temp[i] = 128;
    }
    ret = pfs_raw_write(mq, channel, 0x400, temp, 0);
    if (ret == 2) {
        ret = pfs_raw_write(mq, channel, 0x400, temp, 0);
    }
    if (ret != 0) {
        return ret;
    }
    ret = pfs_raw_read(mq, channel, 0x400, temp);
    if (ret == 2) {
        ret = 4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] != 128) {
        return 11;
    }
    if (!motorDataReady[channel]) {
        for (i = 0; i < 32; i++) {
            motorOnData[i] = 1;
            D_8004F060[i] = 0;
        }
        makeMotorData(channel, 0x600, motorOnData, &motorOnPifRam[channel]);
        makeMotorData(channel, 0x600, D_8004F060, &motorOffPifRam[channel]);
        motorDataReady[channel] = 1;
    }
    return 0;
}
