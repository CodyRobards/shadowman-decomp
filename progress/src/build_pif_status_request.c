extern s32 gPifRamLastChannelWord[];
extern u8 gControllerCount;
extern s32 gPifRam[];
typedef struct { u8 b[8]; } Buf8;

/**
 * Builds the outgoing PIF status-request buffer in gPifRam for SI DMA: zeroes the 15 channel-area
 * words (descending from gPifRamLastChannelWord at gPifRam+0x38), sets the status word at gPifRam+0x3C
 * to 1, then writes one 8-byte channel command {0xFF, 1, 3, statusByte, 0xFF, 0xFF, 0xFF, 0xFF} per
 * controller (gControllerCount of them) and terminates the list with 0xFE. Called with statusByte 0 by
 * init_controller_pif and start_controller_status_dma before they DMA gPifRam.
 */
void build_pif_status_request(u8 statusByte)
{
    Buf8 channelCommand;
    s32 index;
    s32 *clearPtr;
    u8 *writePos;
    u8 *controllerCountPtr;
    s32 *pifRamWords;

    index = 14;
    clearPtr = gPifRamLastChannelWord;
    do {
        *clearPtr = 0;
        clearPtr--;
        index--;
    } while (index >= 0);
    pifRamWords = gPifRam;
    pifRamWords[15] = 1;
    writePos = (u8 *)pifRamWords;
    index = 0;
    controllerCountPtr = &gControllerCount;
    channelCommand.b[0] = 0xFF;
    channelCommand.b[1] = 1;
    channelCommand.b[2] = 3;
    channelCommand.b[3] = statusByte;
    channelCommand.b[4] = 0xFF;
    channelCommand.b[5] = 0xFF;
    channelCommand.b[6] = 0xFF;
    channelCommand.b[7] = 0xFF;
    while (index < *controllerCountPtr) {
        *(Buf8 *)writePos = channelCommand;
        writePos += 8;
        index++;
    }
    *writePos = 0xFE;
}
