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
} PfsRamReadResponse;
extern u8 gPifCommandType;
extern u32 gPifReadBuffer[];
void init_si_queue_and_wait(void);
void build_pfs_read_request(s32, u16);
s32 __osSiRawStartDma(s32, void *);
s32 receive_message(void *, void *, s32);
u8 pfs_data_crc(u8 *);
s32 check_pfs_status(void *, s32);
void release_pad_read_lock(void);

/**
 * Reads one 32-byte block from a Controller Pak on the given channel into buffer, via a PIF DMA
 * request. Verifies the received data CRC; on mismatch it checks Pak status and retries a few times.
 * Returns 0 on success or a Pak error code.
 */
s32 osPfsRawRead(void *msgQueue, s32 channel, u16 address, u8 *buffer) {
    s32 result;
    s32 i;
    u8 *responseBytes;
    PfsRamReadResponse response;
    s32 retriesLeft;

    responseBytes = (u8 *)gPifReadBuffer;
    retriesLeft = 2;
    init_si_queue_and_wait();
    gPifCommandType = 2;
    build_pfs_read_request(channel, address);
    __osSiRawStartDma(1, responseBytes);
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
        response = *(PfsRamReadResponse *)responseBytes;
        result = (response.rxsize & 0xC0) >> 4;
        if (result == 0) {
            if (pfs_data_crc(response.data) != response.datacrc) {
                result = check_pfs_status(msgQueue, channel);
                if (result != 0) {
                    break;
                }
                result = 4;
            } else {
                for (i = 0; i < 32; i++) {
                    *buffer++ = response.data[i];
                }
            }
        } else {
            result = 1;
        }
    } while (result == 4 && retriesLeft-- >= 0);
    release_pad_read_lock();
    return result;
}
