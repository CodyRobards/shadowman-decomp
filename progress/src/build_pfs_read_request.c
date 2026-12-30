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

/* Build a PFS read command in the PIF RAM buffer: mark the buffer active,
 * fill a read-data request (cmd 2, 3 bytes TX / 33 bytes RX, 32 bytes of
 * 0xFF filler so the card returns a page), pad with zeros for the target
 * channel, copy the request in, and terminate with 0xFE. */
void build_pfs_read_request(s32 channel, u16 address) {
    u8 *pifBufferPtr;
    RamRead request;
    s32 index;

    pifBufferPtr = (u8 *)&gPifReadBuffer;
    gPifReadBuffer.pifstatus = 1;
    request.dummy = 0xFF;
    request.txsize = 3;
    request.rxsize = 0x21;
    request.cmd = 2;
    request.address = (address << 5) | pfs_address_crc(address);
    request.datacrc = 0xFF;
    for (index = 0; index < 32; index++) {
        request.data[index] = 0xFF;
    }
    if (channel != 0) {
        for (index = 0; index < channel; index++) {
            *pifBufferPtr++ = 0;
        }
    }
    *(RamRead *)pifBufferPtr = request;
    pifBufferPtr += sizeof(RamRead);
    pifBufferPtr[0] = 0xFE;
}
