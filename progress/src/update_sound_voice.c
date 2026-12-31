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
 * Queues a type-6 audio message asking the sound player to retune an
 * already-playing voice (see find_and_retune_playing_sound, which
 * matches the slot whose tag equals voiceId; if none matches and
 * soundId != -1 it starts that sound instead). Allocates a message
 * buffer and, if one was available, fills it with type 6 in both
 * leading words, voiceId, the two caller bytes unk9/unkA (0 and 0x3F
 * from both callers), volume, floatValue, and soundId, then sends it
 * on gAudioMesgQueue with priority/flag 1. Callers pass a
 * distance-scaled volume and a ROM float constant.
 */
void update_sound_voice(s8 voiceId, s16 soundId, s8 unk9Arg, s8 unkAArg, s16 volume, f32 floatValue) {
    AudioMessage *msg;

    msg = allocate_audio_message_buffer();
    if (msg != 0) {
        msg->messageType = 6;
        msg->unk4 = 6;
        msg->voiceId = voiceId;
        msg->unk9 = unk9Arg;
        msg->unkA = unkAArg;
        msg->volume = volume;
        msg->floatValue = floatValue;
        msg->soundId = soundId;
        send_message(&gAudioMesgQueue, msg, 1);
    }
}
