typedef struct {
    s32 unk0;
    s32 unk4;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 padB;
    s16 unkC;
    s16 unkE;
    f32 unk10;
} Msg80108A18;

Msg80108A18 *allocate_audio_message_buffer(void);
void sendMessage(void *, void *, s32);
extern s32 gAudioMesgQueue;

void update_sound_voice(s8 arg0, s16 arg1, s8 arg2, s8 arg3, s16 arg4, f32 arg5) {
    Msg80108A18 *msg;

    msg = allocate_audio_message_buffer();
    if (msg != 0) {
        msg->unk0 = 6;
        msg->unk4 = 6;
        msg->unk8 = arg0;
        msg->unk9 = arg2;
        msg->unkA = arg3;
        msg->unkE = arg4;
        msg->unk10 = arg5;
        msg->unkC = arg1;
        sendMessage(&gAudioMesgQueue, msg, 1);
    }
}

