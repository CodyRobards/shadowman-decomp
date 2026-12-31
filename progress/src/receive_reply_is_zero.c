extern s32 receive_message(s32, s32 *, s32);
extern s32 send_message(s32 *, s32 *, s32);
extern s32 gReplyRequestMessage[];
extern s32 gSineToggleQueue;

/**
 * Synchronisation round-trip: stores the caller's message queue as the message payload, sends the
 * message to the global queue, then blocks receiving the reply on the caller's own queue. Returns
 * whether the reply message is 0. All current callers pass &gSaveMenuState and drop the result, using
 * it as a barrier before stopping audio channels.
 */
s32 receive_reply_is_zero(s32 replyQueue) {
    s32 reply;
    s32 *message;

    message = gReplyRequestMessage;
    message[1] = replyQueue;
    send_message(&gSineToggleQueue, gReplyRequestMessage, 1);
    receive_message(replyQueue, &reply, 1);
    message[1] = 0;
    return reply == 0;
}

