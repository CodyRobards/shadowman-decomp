s32 list_insert_node();
u32 render_audio_buffer();
s32 get_ai_status();
s32 receive_message();
s32 set_os_event_message();
extern s32 gAudioFrameCounter;
extern char gAudioFrameBuffers[];
extern char gAudioThreadQueue[];

/**
 * Audio synthesis thread entry point, started by audio_manager_init on gAudioThreadQueue. It registers
 * event 6 to arrive as message 4, then loops receiving messages: message 3 hangs forever, message 4
 * (or every 21st message 2) renders successive frame buffers (selected by gAudioFrameCounter % 3) via
 * render_audio_buffer while the AI DMA is not busy, passing the previously rendered buffer each time.
 */
void audio_synth_thread(void) {
    s32 threadNode[4];
    u32 message;
    u32 lastBuffer;
    u32 msg2Count;

    lastBuffer = 0;
    msg2Count = 0;
    set_os_event_message(6, gAudioThreadQueue, 4);
    list_insert_node(threadNode, gAudioThreadQueue, 3);
    for (;;) {
        receive_message(gAudioThreadQueue, &message, 1);
        switch (message) {
            case 3:
                goto hang;
            case 2:
                msg2Count += 1;
                if (msg2Count < 0x15) {
                    continue;
                }
                msg2Count = 0;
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
            lastBuffer = render_audio_buffer(gAudioFrameBuffers + ((u32)((u32)gAudioFrameCounter % 3)) * 0x1C, lastBuffer, ((u32)((u32)gAudioFrameCounter % 3)));
            if (lastBuffer == 0) {
                break;
            }
        }
    }
hang:
    for (;;) { }
}

