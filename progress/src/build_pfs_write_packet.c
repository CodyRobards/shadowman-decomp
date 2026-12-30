typedef struct {
    u8 ramarray[15 * 4];
    u32 pifstatus;
} PifRam;
extern PifRam gPifReadBuffer;
u8 pfs_address_crc(u16);

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 address;
    u8 data[32];
    u8 datacrc;
} RamWrite;

void build_pfs_write_packet(s32 channel, u16 address, u8 *buffer) {
    u8 *ptr;
    RamWrite f;
    s32 i;

    ptr = (u8 *)&gPifReadBuffer;
    gPifReadBuffer.pifstatus = 1;
    f.dummy = 0xFF;
    f.txsize = 0x23;
    f.rxsize = 1;
    f.cmd = 3;
    f.address = (address << 5) | pfs_address_crc(address);
    f.datacrc = 0xFF;
    for (i = 0; i < 32; i++) {
        f.data[i] = *buffer++;
    }
    if (channel != 0) {
        for (i = 0; i < channel; i++) {
            *ptr++ = 0;
        }
    }
    *(RamWrite *)ptr = f;
    ptr += sizeof(RamWrite);
    ptr[0] = 0xFE;
}
