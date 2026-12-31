extern u32 gDisplayListPosLayer2;
extern u32 gPendingOtherModeLMask;

/**
 * Layer-2 slice of set_other_mode_l_bits: for each requested bit (4 -> 0x400, 0x20 -> 0x20000) not
 * yet recorded in gPendingOtherModeLMask, records it and emits a G_SETOTHERMODE_L packet (0xD9...)
 * to layer 2's display list, advancing gDisplayListPosLayer2. Emits nothing if both bits were
 * already recorded.
 */
void queue_pending_other_mode_l_layer2(s32 requestMask) {
    u32 otherModeBits;
    u32 displayListPos;
    u32 *packet;

    if (requestMask & 0x24) {
        otherModeBits = 0;
        if ((requestMask & 4) && !(gPendingOtherModeLMask & 4)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask |= 4;
        }
        if ((requestMask & 0x20) && !(gPendingOtherModeLMask & 0x20)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask |= 0x20;
        }
        if (otherModeBits != 0) {
            displayListPos = gDisplayListPosLayer2;
            packet = (u32 *)displayListPos;
            displayListPos += 8;
            gDisplayListPosLayer2 = displayListPos;
            packet[0] = 0xD9FFFFFF;
            packet[1] = otherModeBits;
        }
    }
}
