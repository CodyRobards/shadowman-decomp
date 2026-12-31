extern u8 gPifReadBuffer[];

/**
 * Decodes one channel's 6-byte PIF pak reply from gPifReadBuffer (each
 * earlier channel takes one byte, so the reply starts at +channel).
 * outResponse receives: a little-endian s16 data word (reply bytes 3-4) and
 * the byte-5 pak status at outResponse[2], but only when the top two bits of
 * reply byte 1 are clear; outResponse[3] always gets those bits shifted down
 * by 4 (check_pfs_status tests the resulting word). Called by
 * check_pfs_status after the SI DMA read of the pak command packet.
 */
void parse_pif_pak_response(s32 channel, u8 *outResponse) {
    struct {
        u8 byte0;
        u8 statusByte;
        u8 unused2;
        u8 dataByte0;
        u8 dataByte1;
        u8 pakStatus;
    } reply;
    u8 *replyPtr;
    s32 i;
    u8 statusHigh;

    replyPtr = gPifReadBuffer;
    for (i = 0; i < channel; i++) {
        replyPtr++;
    }
    reply = *(typeof(reply) *)replyPtr;
    statusHigh = (reply.statusByte & 0xC0) >> 4;
    outResponse[3] = statusHigh;
    if (statusHigh == 0) {
        *(s16 *)outResponse = (s16)(reply.dataByte0 | (reply.dataByte1 << 8));
        outResponse[2] = reply.pakStatus;
    }
}
