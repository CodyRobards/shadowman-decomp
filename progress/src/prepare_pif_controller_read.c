typedef struct { u8 b[8]; } Ent;
extern u8 gControllerCount[];
#define gControllerCount gControllerCount[0]
extern u8 gPifCommandType;
extern Ent gPifReadBuffer[];
/**
 * Builds the outgoing PIF controller-status request in gPifReadBuffer for SI DMA: stores statusByte (0
 * from its caller) as the command type, sets the status word at word 15 to 1, writes one 8-byte
 * channel command {0xFF,1,3,statusByte,0xFF,0xFF,0xFF,0xFF} per controller (gControllerCount of them),
 * and terminates the list with 0xFE. Called by poll_controller_status_via_pif_dma before it DMAs the
 * buffer.
 */
void prepare_pif_controller_read(u8 statusByte) {
    Ent channelCommand;
    Ent *writePos;
    s32 channelIndex;

    gPifCommandType = statusByte;
    writePos = gPifReadBuffer;
    ((s32 *)writePos)[15] = 1;
    channelCommand.b[0] = 0xFF;
    channelCommand.b[1] = 1;
    channelCommand.b[2] = 3;
    channelCommand.b[3] = statusByte;
    channelCommand.b[4] = 0xFF;
    channelCommand.b[5] = 0xFF;
    channelCommand.b[6] = 0xFF;
    channelCommand.b[7] = 0xFF;
    for (channelIndex = 0; channelIndex < gControllerCount; channelIndex++) {
        *writePos++ = channelCommand;
    }
    writePos->b[0] = 0xFE;
}
