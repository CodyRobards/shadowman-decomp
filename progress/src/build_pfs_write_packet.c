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

/**
 * Builds a 32-byte PFS RAM write packet in the PIF read buffer (called by
 * osPfsRawWrite): dummy 0xFF, txsize 0x23, rxsize 1, cmd 3, the address
 * packed as (address << 5) | pfs_address_crc(address), the 32 data bytes,
 * and datacrc 0xFF. One zero byte is emitted per skipped channel before
 * the packet, a 0xFE terminator follows it, and the PIF status word is
 * set to 1.
 */
void build_pfs_write_packet(s32 channel, u16 pfsAddress, u8 *dataBuffer) {
    u8 *pifPos;
    RamWrite packet;
    s32 byteIndex;

    pifPos = (u8 *)&gPifReadBuffer;
    gPifReadBuffer.pifstatus = 1;
    packet.dummy = 0xFF;
    packet.txsize = 0x23;
    packet.rxsize = 1;
    packet.cmd = 3;
    packet.address = (pfsAddress << 5) | pfs_address_crc(pfsAddress);
    packet.datacrc = 0xFF;
    for (byteIndex = 0; byteIndex < 32; byteIndex++) {
        packet.data[byteIndex] = *dataBuffer++;
    }
    if (channel != 0) {
        for (byteIndex = 0; byteIndex < channel; byteIndex++) {
            *pifPos++ = 0;
        }
    }
    *(RamWrite *)pifPos = packet;
    pifPos += sizeof(RamWrite);
    pifPos[0] = 0xFE;
}
