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
} RamRead;

void build_pfs_read_request(s32 channel, u16 address) {
    u8 *ptr;
    RamRead f;
    s32 i;

    ptr = (u8 *)&gPifReadBuffer;
    gPifReadBuffer.pifstatus = 1;
    f.dummy = 0xFF;
    f.txsize = 3;
    f.rxsize = 0x21;
    f.cmd = 2;
    f.address = (address << 5) | pfs_address_crc(address);
    f.datacrc = 0xFF;
    for (i = 0; i < 32; i++) {
        f.data[i] = 0xFF;
    }
    if (channel != 0) {
        for (i = 0; i < channel; i++) {
            *ptr++ = 0;
        }
    }
    *(RamRead *)ptr = f;
    ptr += sizeof(RamRead);
    ptr[0] = 0xFE;
}

