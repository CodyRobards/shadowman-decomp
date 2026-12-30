extern u8 gControllerCount[];
extern u8 gPifRam[];
extern s32 gPifRamStatusWord;
typedef struct { u8 b[4]; u16 h; s8 c[2]; } PifChannelCommand;

/**
 * Build the outgoing PIF pad-read request in gPifRam for SI DMA: zero the
 * 15 channel-area words (backwards from gPifRam+0x38), set the status word
 * at gPifRam+0x3C to 1, then write one 8-byte channel command
 * {0xFF, 1, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF} (command 4: read pads) per
 * controller (gControllerCount of them) and terminate the list with 0xFE.
 * The pad-read sibling of build_pif_status_request (command 3); called by
 * start_controller_pad_read_dma before it DMAs gPifRam.
 */
void build_pif_pad_read_request(void) {
    PifChannelCommand channelCommand;
    s32 index;
    u8 *writePos = gPifRam;
    u8 *controllerCountPtr;
    s32 *clearPtr;
    for (index = 14, clearPtr = (s32 *)(writePos + 0x38); index >= 0; index--, clearPtr--) *clearPtr = 0;
    gPifRamStatusWord = 1;
    index = 0;
    channelCommand.b[0] = 0xFF;
    channelCommand.b[1] = 1;
    channelCommand.b[2] = 4;
    channelCommand.b[3] = 1;
    channelCommand.h = 0xFFFF;
    controllerCountPtr = gControllerCount;
    channelCommand.c[0] = 0xFF;
    channelCommand.c[1] = 0xFF;
    for (index = 0; index < *controllerCountPtr; index++) { *(PifChannelCommand *)writePos = channelCommand; writePos += 8; }
    *writePos = 0xFE;
}
