typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 addrh;
    u8 addrl;
    u8 data[32];
    u8 datacrc;
    u8 end;
} RamFmt115120;
extern u8 gPifCommandType;
extern u32 gPifReadBuffer[];
void init_si_queue_and_wait(void);
void build_pfs_write_packet(s32, u16, u8 *);
s32 __osSiRawStartDma(s32, void *);
s32 receive_message(void *, void *, s32);
u8 pfs_data_crc(u8 *);
s32 check_pfs_status(void *, s32);
void release_pad_read_lock(void);

/**
 * Writes one 32-byte block to a Controller Pak on the given channel from buffer, via a PIF DMA request
 * (unless a protected low address is given without force). Verifies the received data CRC against the
 * buffer; on mismatch it checks Pak status and retries a few times. Returns 0 on success or a Pak
 * error code.
 */
s32 osPfsRawWrite(void *msgQueue, s32 channel, u16 address, u8 *buffer, s32 force) {
    s32 result;
    s32 i;
    u8 *responseBytes;
    RamFmt115120 response;
    s32 retriesLeft = 2;

    if (force != 1 && address < 7 && address != 0) {
        return 0;
    }
    init_si_queue_and_wait();
    gPifCommandType = 3;
    build_pfs_write_packet(channel, address, buffer);
    __osSiRawStartDma(1, gPifReadBuffer);
    receive_message(msgQueue, NULL, 1);
    do {
        __osSiRawStartDma(0, gPifReadBuffer);
        receive_message(msgQueue, NULL, 1);
        responseBytes = (u8 *)gPifReadBuffer;
        if (channel != 0) {
            for (i = 0; i < channel; i++) {
                responseBytes++;
            }
        }
        response = *(RamFmt115120 *)responseBytes;
        result = (response.rxsize & 0xC0) >> 4;
        if (result == 0) {
            if (pfs_data_crc(buffer) != response.datacrc) {
                result = check_pfs_status(msgQueue, channel);
                if (result != 0) {
                    break;
                }
                result = 4;
            }
        } else {
            result = 1;
        }
    } while (result == 4 && retriesLeft-- >= 0);
    release_pad_read_lock();
    return result;
}
