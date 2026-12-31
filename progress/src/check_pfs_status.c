extern u8 gPifReadBuffer[];
s32 __osSiRawStartDma(s32, void *);
s32 build_pif_pak_command_packet(s32);
s32 parse_pif_pak_response(s32, void *);
s32 receive_message(s32, void *, s32);

/**
 * Checks the controller Pak on a channel: builds the PIF pak command packet, DMAs it to the PIF and
 * reads the response back, then decodes the response status byte. Returns 2 when status bits 0 and 1
 * are both set, 1 when the masked status word is not 0x100, 4 when status bit 2 is set, and otherwise
 * the SI DMA read status (0 on success). Callers such as pfs_mount and osPfsRawRead/Write treat any
 * nonzero return as failure.
 */
s32 check_pfs_status(s32 queue, s32 channel) {
    u8 response[8];
    u8 message[8];
    s32 dmaStatus;

    build_pif_pak_command_packet(channel);
    __osSiRawStartDma(1, gPifReadBuffer);
    receive_message(queue, message, 1);
    dmaStatus = __osSiRawStartDma(0, gPifReadBuffer);
    receive_message(queue, message, 1);
    parse_pif_pak_response(channel, response);
    if ((response[2] & 1) && (response[2] & 2)) {
        return 2;
    }
    if ((*(u16 *)&response[2] & 0x1FF) != 0x100) {
        return 1;
    }
    if (response[2] & 4) {
        return 4;
    }
    return dmaStatus;
}

