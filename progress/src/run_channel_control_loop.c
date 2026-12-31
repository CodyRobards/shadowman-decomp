typedef struct { s32 q[6]; void *msgs[5]; u8 clientRegistered; u8 enabled; u8 unk2E; u8 pad2F[5]; s32 channelIndex; } ChannelQueueState;
typedef struct { s32 type; void *reply; s32 channel; } ChannelMsg;
typedef struct { u8 pad[5]; u8 unk5; } A8022B5F0;
typedef struct { u8 pad[0x1C]; u16 unk1C; } B8022B5F0;
typedef struct { s32 c[4]; } ListNode16;
void osCreateMesgQueue(void *, void **, s32);
void list_insert_node(ListNode16 *, void *, s32);
void list_remove_node(ListNode16 *);
void receive_message(void *, ChannelMsg **, s32);
void send_message(void *, void *, s32);
void send_channel_stop_message(void);
extern ChannelQueueState gSineOnOffState;
extern A8022B5F0 gEffectState;
extern B8022B5F0 gCameraMotion;
extern s32 D_800458F0;
extern u8 gSineToggleQueue[];
extern u8 gSineOffMessage[];
extern void (*D_8002D1D0[])(ChannelMsg *);
extern s32 (*D_8002D1E0[])(void);

/**
 * Never-returning channel control loop. Creates the message queue at
 * gSineOnOffState (5 slots), registers a priority-2 list client, then loops
 * receiving messages: type 0/1 toggle the enabled flag, type 2 (start)
 * records the channel index, calls its handler from D_8002D1D0 and lazily
 * registers a priority-1 client, and type 3 (stop) unregisters that client
 * and notifies queue gSineToggleQueue. The sentinel messages 2 and 3 handle
 * effect/camera-driven shutdown, parking in an inner receive loop on 3.
 * Other messages get an empty reply sent back to msg->reply.
 */
void run_channel_control_loop(void)
{
    ListNode16 clientPrio1;
    ListNode16 clientPrio2;
    ChannelMsg *msg;

    osCreateMesgQueue(&gSineOnOffState, gSineOnOffState.msgs, 5);
    gSineOnOffState.enabled = 0;
    gSineOnOffState.clientRegistered = 0;
    list_insert_node(&clientPrio2, &gSineOnOffState, 2);
    for (;;) {
        receive_message(&gSineOnOffState, &msg, 1);
        if (msg == (ChannelMsg *)2) {
            if (gEffectState.unk5 == 0 || D_800458F0 != 0 || (gCameraMotion.unk1C & 4)) {
                send_channel_stop_message();
            }
            if (D_8002D1E0[gSineOnOffState.channelIndex]()) {
                gSineOnOffState.unk2E = 0;
                send_message(gSineToggleQueue, gSineOffMessage, 0);
                list_remove_node(&clientPrio1);
                gSineOnOffState.clientRegistered = 0;
            }
            continue;
        }
        if (msg == (ChannelMsg *)3) {
            send_message(gSineToggleQueue, gSineOffMessage, 0);
            for (;;) {
                receive_message(&gSineOnOffState, &msg, 1);
            }
        }
        {
            s32 t = msg->type;
            if (t == 1) goto off;
            if (t == 0) goto on;
            if (t == 2) goto start;
            if (t == 3) goto stop;
            goto done;
        on:
            gSineOnOffState.enabled = 1;
            goto done;
        off:
            gSineOnOffState.enabled = 0;
            goto done;
        start:
            if (gSineOnOffState.enabled) {
                gSineOnOffState.channelIndex = msg->channel;
                if (D_8002D1D0[gSineOnOffState.channelIndex]) {
                    D_8002D1D0[gSineOnOffState.channelIndex](msg);
                }
                if (!gSineOnOffState.clientRegistered) {
                    list_insert_node(&clientPrio1, &gSineOnOffState, 1);
                    gSineOnOffState.clientRegistered = 1;
                }
            }
            goto done;
        stop:
            if (gSineOnOffState.clientRegistered) {
                list_remove_node(&clientPrio1);
                gSineOnOffState.clientRegistered = 0;
            }
            gSineOnOffState.unk2E = 0;
            send_message(gSineToggleQueue, gSineOffMessage, 1);
        done:
            ;
        }
        if (msg->reply) {
            send_message(msg->reply, 0, 0);
        }
    }
}
