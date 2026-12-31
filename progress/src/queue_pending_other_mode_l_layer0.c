extern u32 gDisplayListPosLayer0;
extern u32 gPendingOtherModeLMask;

/**
 * Layer-0 slice that queues pending G_SETOTHERMODE_L bits: for each requested bit (1 -> 0x400, 8 ->
 * 0x20000) not already pending in gPendingOtherModeLMask, it marks the bit pending and appends a
 * 0xD9FFFFFF packet carrying the accumulated mode bits to layer 0's display list. The flush half is
 * emit_othermode_layer0, called right after this by build_and_enqueue_model_display_list.
 */
void queue_pending_other_mode_l_layer0(s32 requestMask) {
    u32 otherModeBits;
    uintptr_t listPos;
    u32 *packet;

    if (requestMask & 9) {
        otherModeBits = 0;
        if ((requestMask & 1) && !(gPendingOtherModeLMask & 1)) {
            otherModeBits = 0x400;
            gPendingOtherModeLMask |= 1;
        }
        if ((requestMask & 8) && !(gPendingOtherModeLMask & 8)) {
            otherModeBits |= 0x20000;
            gPendingOtherModeLMask |= 8;
        }
        if (otherModeBits != 0) {
            listPos = gDisplayListPosLayer0;
            packet = (u32 *)listPos;
            listPos += 8;
            gDisplayListPosLayer0 = listPos;
            packet[0] = 0xD9FFFFFF;
            packet[1] = otherModeBits;
        }
    }
}
