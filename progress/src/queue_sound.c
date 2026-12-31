typedef struct {
    s32 messageType;
    s32 unk4;
    s8 voiceId;
    s8 unk9;
    s8 unkA;
    s8 padB;
    s16 soundId;
    s16 volume;
    f32 floatValue;
} AudioMessage;

AudioMessage *allocate_audio_message_buffer(void);
void send_message(void *, void *, s32);
extern s32 gAudioMesgQueue;

/**
 * Queues a one-shot sound on the audio thread: unless soundId is -1 ("no
 * sound"), it allocates a free audio-message buffer and, if one is available,
 * fills it as a type-3/sub-kind-5 message carrying the given byte parameter,
 * soundId and volume, then sends it on gAudioMesgQueue. Callers typically
 * pass 0x3F for the byte and 0x7FFF (near-max) for the volume. Does nothing
 * when soundId is -1 or no message buffer is free.
 */
void queue_sound(s16 soundId, s32 byteParam, s32 volume) {
    AudioMessage *msg;

    if (soundId != -1) {
        msg = allocate_audio_message_buffer();
        if (msg != NULL) {
            msg->messageType = 3;
            msg->unk4 = 5;
            msg->unkA = byteParam;
            msg->soundId = soundId;
            msg->volume = volume;
            send_message(&gAudioMesgQueue, msg, 1);
        }
    }
}
