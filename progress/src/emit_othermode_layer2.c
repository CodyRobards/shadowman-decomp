extern u32 gDisplayListPosLayer2;
extern u32 gPendingOtherModeLMask;

/**
 * Layer-2 slice of flush_pending_other_mode_l: when requestMask selects layer 2 (bits 4 and 0x20) and
 * those bits are pending in gPendingOtherModeLMask, it builds the other-mode bits (0x400 for bit 4,
 * 0x20000 for bit 0x20), clears the pending bits, and appends a G_SETOTHERMODE_L packet (opcode 0xD9
 * with the inverted mode word, second word zero) to layer 2's display list, advancing
 * gDisplayListPosLayer2 past it. Emits nothing when nothing is pending for layer 2.
 */
void emit_othermode_layer2(s32 requestMask) {
    u32 otherModeBits;
    u32 displayListPos;
    u32 *packet;

    if (requestMask & 0x24) {
        otherModeBits = 0;
        if ((requestMask & 4) && (gPendingOtherModeLMask & 4)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask &= ~4;
        }
        if ((requestMask & 0x20) && (gPendingOtherModeLMask & 0x20)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask &= ~0x20;
        }
        if (otherModeBits != 0) {
            displayListPos = gDisplayListPosLayer2;
            packet = (u32 *)displayListPos;
            displayListPos += 8;
            gDisplayListPosLayer2 = displayListPos;
            packet[0] = (~otherModeBits & 0xFFFFFF) | 0xD9000000;
            packet[1] = 0;
        }
    }
}

