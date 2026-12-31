extern u32 gDisplayListPosLayer0;
extern u32 gPendingOtherModeLMask;

/**
 * Layer-0 slice of flush_pending_other_mode_l: when requestMask selects layer 0 (bits 1 and 8) and
 * those bits are pending in gPendingOtherModeLMask, it builds the other-mode bits (0x400 for bit 1,
 * 0x20000 for bit 8), clears the pending bits, and appends a G_SETOTHERMODE_L packet (opcode 0xD9 with
 * the inverted mode word, second word zero) to layer 0's display list. Emits nothing when nothing is
 * pending for layer 0.
 */
void emit_othermode_layer0(s32 requestMask) {
    u32 otherModeBits;
    u32 listPos;
    u32 *packet;

    if (requestMask & 9) {
        otherModeBits = 0;
        if ((requestMask & 1) && (gPendingOtherModeLMask & 1)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask &= ~1;
        }
        if ((requestMask & 8) && (gPendingOtherModeLMask & 8)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask &= ~8;
        }
        if (otherModeBits != 0) {
            listPos = gDisplayListPosLayer0;
            packet = (u32 *)listPos;
            listPos += 8;
            gDisplayListPosLayer0 = listPos;
            packet[0] = (~otherModeBits & 0xFFFFFF) | 0xD9000000;
            packet[1] = 0;
        }
    }
}

