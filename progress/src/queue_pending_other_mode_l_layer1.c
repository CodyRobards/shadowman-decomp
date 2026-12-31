extern u32 gDisplayListPos;
extern u32 gPendingOtherModeLMask;

/**
 * Layer-1 other-mode queueing: for request bits 2 and 0x10 not yet pending in gPendingOtherModeLMask,
 * builds the other-mode bits (0x400 / 0x20000), marks them pending, and appends a G_SETOTHERMODE_L
 * clear packet (0xD9FFFFFF, bits) to layer 1's display list.
 */
void queue_pending_other_mode_l_layer1(s32 requestMask) {
    u32 otherModeBits;
    u32 temp_v0;
    u32 *temp_a0;

    if (requestMask & 0x12) {
        otherModeBits = 0;
        if ((requestMask & 2) && !(gPendingOtherModeLMask & 2)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask |= 2;
        }
        if ((requestMask & 0x10) && !(gPendingOtherModeLMask & 0x10)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask |= 0x10;
        }
        if (otherModeBits != 0) {
            temp_v0 = gDisplayListPos;
            temp_a0 = (u32 *)temp_v0;
            temp_v0 += 8;
            gDisplayListPos = temp_v0;
            temp_a0[0] = 0xD9FFFFFF;
            temp_a0[1] = otherModeBits;
        }
    }
}

