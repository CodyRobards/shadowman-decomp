typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} __OSContRequesFormat;

typedef struct {
    u16 type;
    u8  status;
    u8  errno;
} OSContStatus;

extern u8 gPifReadBuffer[];
extern u8 gControllerCount[];
#define gControllerCount (gControllerCount[0])

/**
 * Parses the PIF controller-status replies in gPifReadBuffer, one 8-byte request-format reply per
 * controller channel. For each channel it derives the error code from the top bits of rxsize into
 * statuses[].errno; channels with no error (errno 0) also fill in type (typel:typeh) and status and
 * set their bit in *respondedMask. Called by poll_controller_status_via_pif_dma after the SI DMA
 * completes.
 */
void parse_pif_controller_read_buffer(u8 *respondedMask, OSContStatus *statuses)
{
    u8 *requestPtr;
    __OSContRequesFormat request;
    int channelIndex;
    u8 respondedBits = 0;

    requestPtr = gPifReadBuffer;

    for (channelIndex = 0; channelIndex < gControllerCount; channelIndex++, requestPtr += sizeof(request), statuses++) {
        request = *((__OSContRequesFormat *)requestPtr);
        statuses->errno = ((request.rxsize & 0xC0) >> 4);

        if (statuses->errno != 0) {
            continue;
        }

        statuses->type = (request.typel << 8) | request.typeh;
        statuses->status = request.status;
        respondedBits |= (1 << channelIndex);
    }
    *respondedMask = respondedBits;
}
