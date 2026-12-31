typedef struct { s32 word0; s32 word1; } OtherModePacket;
extern OtherModePacket *gDisplayListPos;
extern s32 gPendingOtherModeLMask;

/**
 * Layer-1 slice of flush_pending_other_mode_l: when requestMask
 * selects layer 1 (bits 2 and 0x10) and those bits are pending in
 * gPendingOtherModeLMask, it builds the other-mode bits (0x400 for
 * bit 2, 0x20000 for bit 0x10), clears the pending bits, and appends
 * a G_SETOTHERMODE_L packet (opcode 0xD9 with the inverted mode
 * word, second word zero) to layer 1's display list, advancing
 * gDisplayListPos past it. Emits nothing when nothing is pending
 * for layer 1.
 */
void emit_othermode_layer1(s32 requestMask) {
    s32 otherModeBits;
    OtherModePacket *packet;
    if (requestMask & 0x12) {
        otherModeBits = 0;
        if ((requestMask & 2) && (gPendingOtherModeLMask & 2)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask &= ~2;
        }
        if ((requestMask & 0x10) && (gPendingOtherModeLMask & 0x10)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask &= ~0x10;
        }
        if (otherModeBits != 0) {
            packet = gDisplayListPos++;
            packet->word0 = (~otherModeBits & 0xFFFFFF) | 0xD9000000;
            packet->word1 = 0;
        }
    }
}
