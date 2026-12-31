extern char gPifReadBuffer[];
extern s8 gPifCommandType;

typedef struct {
    s8 byte0;
    s8 byte1;
    s8 byte2;
    s8 byte3;
    s8 byte4;
    s8 byte5;
} Pack6;

/**
 * Builds the PIF pak command packet in gPifReadBuffer for check_pfs_status:
 * sets the word at +0x3C to 1, clears gPifCommandType, zero-fills the first
 * `channel` bytes (the slots of earlier channels), then writes the six-byte
 * command {1, 3, 0, 0xFF, 0xFF, 0xFF} followed by a 0xFE terminator byte.
 */
void build_pif_pak_command_packet(s32 channel) {
    s32 offset;
    Pack6 command;
    Pack6 *cursor;
    u8 padByte;
    char *buffer;

    buffer = gPifReadBuffer;
    *(s32 *)(buffer + 0x3C) = 1;
    cursor = (Pack6 *)buffer;
    offset = 0;
    command.byte0 = 1;
    command.byte1 = 3;
    gPifCommandType = 0;
    command.byte2 = 0;
    padByte = 0xFF;
    command.byte3 = padByte;
    command.byte4 = padByte;
    command.byte5 = padByte;
    if (channel > 0) {
        do {
            *(s8 *)cursor = 0;
            offset++;
            cursor = (Pack6 *)((s8 *)cursor + 1);
        } while (offset < channel);
    }
    *cursor = command;
    ((u8 *)cursor)[6] = 0xFE;
}
