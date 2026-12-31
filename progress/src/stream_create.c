extern s32 gTlbPageManagerQueue;
s32 receive_message(s32 *, void **, s32);
s32 send_message(s32 *, s16 *, s32);
void osCreateMesgQueue(s32 *, s32 *, s32);

/* Message to the TLB page manager thread (gTlbPageManagerQueue): a type word
 * (2 = allocate/open, 3 = follow-up) followed by three argument words. In the
 * type-2 message arg1 is the address of the caller's reply queue; in the
 * type-3 message arg0 is a page-aligned size (reply u16 at +6, << 12),
 * arg1 is the first reply itself and arg2 is again the reply queue. */
typedef struct {
    s16 type;
    s16 pad;
    s32 arg0;
    s32 arg1;
    s32 arg2;
} TlbPageManagerMessage;

/**
 * Open a stream through the TLB page manager. Creates a one-slot reply queue
 * on the stack, sends a type-2 request carrying requestArg and the queue
 * address to the page-manager thread, and waits for its reply. Then sends a
 * type-3 follow-up whose arg0 is the page-aligned size read from the first
 * reply (u16 at +6, shifted left 12) and whose arg1/arg2 are that reply and
 * the queue address, clearing the reply's word at +8. Returns the payload of
 * the second reply (the caller, update_music, adds gMusicArchive to it to
 * form the stream base). The casts of the queue/reply pointers to s32 are
 * the game's message-passing convention and are kept for the match.
 */
s32 stream_create(s32 requestArg) {
    s32 replyQueue[6];
    TlbPageManagerMessage request;
    TlbPageManagerMessage followUp;
    s32 replyBuffer[1];
    void *firstReply;
    void *secondReply;

    osCreateMesgQueue(replyQueue, replyBuffer, 1);
    request.type = 2;
    request.arg0 = requestArg;
    request.arg1 = (s32)replyQueue;
    send_message(&gTlbPageManagerQueue, (s16 *)&request, 1);
    receive_message(replyQueue, &firstReply, 1);
    followUp.type = 3;
    followUp.arg0 = (s32)((u16 *)firstReply)[3] << 12;
    followUp.arg2 = (s32)replyQueue;
    followUp.arg1 = (s32)firstReply;
    ((s32 *)firstReply)[2] = 0;
    send_message(&gTlbPageManagerQueue, (s16 *)&followUp, 1);
    receive_message(replyQueue, &secondReply, 1);
    return (s32)secondReply;
}
