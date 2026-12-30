s32 list_insert_node();
u32 render_audio_buffer();
s32 get_ai_status();
s32 receiveMessage();
s32 set_os_event_message();
extern s32 gAudioFrameCounter;
extern char gAudioFrameBuffers[];
extern char gAudioThreadQueue[];

void audio_synth_thread(void) {
    s32 sp10[4];
    u32 sp20;
    u32 s2;
    u32 s3;

    s2 = 0;
    s3 = 0;
    set_os_event_message(6, gAudioThreadQueue, 4);
    list_insert_node(sp10, gAudioThreadQueue, 3);
    for (;;) {
        receiveMessage(gAudioThreadQueue, &sp20, 1);
        switch (sp20) {
            case 3:
                goto hang;
            case 2:
                s3 += 1;
                if (s3 < 0x15) {
                    continue;
                }
                s3 = 0;
                break;
            case 4:
                break;
            default:
                continue;
        }
        for (;;) {
            if (get_ai_status() & 0x80000000) {
                break;
            }
            s2 = render_audio_buffer(gAudioFrameBuffers + ((u32)((u32)gAudioFrameCounter % 3)) * 0x1C, s2, ((u32)((u32)gAudioFrameCounter % 3)));
            if (s2 == 0) {
                break;
            }
        }
    }
hang:
    for (;;) { }
}

