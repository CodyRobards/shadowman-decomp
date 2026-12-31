extern s32 receive_reply_is_zero(void *);
extern s32 send_message(void *, void *, s32);
extern s32 receive_message(void *, void *, s32);
extern char gSineOnOffState[];
extern char gSaveMenuState[];

typedef struct {
    s32 sp10;
    s32 sp14;
} UnkMsg;

/**
 * Message handshake with the sine on/off queue, used as an audio-stop barrier during exit teardown:
 * builds a two-word message whose second word is the gSaveMenuState queue (its reply queue), sets the
 * first word from the receive_reply_is_zero round-trip on that queue (0 when it reports a zero reply,
 * otherwise 1), sends the message to gSineOnOffState, then blocks receiving the reply on
 * gSaveMenuState.
 */
void perform_sine_state_message_handshake(void) {
    UnkMsg sineMessage;
    s32 pad[3];
    s64 reply[1];

    sineMessage.sp14 = (s32)gSaveMenuState;
    if (receive_reply_is_zero((void *)sineMessage.sp14) != 0) {
        sineMessage.sp10 = 0;
    } else {
        sineMessage.sp10 = 1;
    }
    send_message(gSineOnOffState, &sineMessage, 1);
    receive_message(gSaveMenuState, reply, 1);
}

