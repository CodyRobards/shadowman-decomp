typedef struct { s32 q[6]; void *msgs[5]; u8 clientRegistered; u8 enabled; u8 unk2E; u8 pad2F[5]; s32 channelIndex; } ChannelQueueState;
typedef struct { s32 type; void *reply; s32 channel; } ChannelMsg;
typedef struct { u8 pad[5]; u8 unk5; } A8022B5F0;
typedef struct { u8 pad[0x1C]; u16 unk1C; } B8022B5F0;
typedef struct { s32 c[4]; } ListNode16;
void osCreateMesgQueue(void *, void **, s32);
void list_insert_node(ListNode16 *, void *, s32);
void list_remove_node(ListNode16 *);
void receiveMessage(void *, ChannelMsg **, s32);
void sendMessage(void *, void *, s32);
void func_8022B090(void);
extern ChannelQueueState D_80059738;
extern A8022B5F0 gEffectState;
extern B8022B5F0 gCameraMotion;
extern s32 D_800458F0;
extern u8 D_8005901C[];
extern u8 D_8002D1C0[];
extern void (*D_8002D1D0[])(ChannelMsg *);
extern s32 (*D_8002D1E0[])(void);

/**
 * Never-returning channel control loop. Creates the message queue at
 * D_80059738 (5 slots), registers a priority-2 list client, then loops
 * receiving messages: type 0/1 toggle the enabled flag, type 2 (start)
 * records the channel index, calls its handler from D_8002D1D0 and lazily
 * registers a priority-1 client, and type 3 (stop) unregisters that client
 * and notifies queue D_8005901C. The sentinel messages 2 and 3 handle
 * effect/camera-driven shutdown, parking in an inner receive loop on 3.
 * Other messages get an empty reply sent back to msg->reply.
 */
void run_channel_control_loop(void)
{
    ListNode16 clientPrio1;
    ListNode16 clientPrio2;
    ChannelMsg *msg;

    osCreateMesgQueue(&D_80059738, D_80059738.msgs, 5);
    D_80059738.enabled = 0;
    D_80059738.clientRegistered = 0;
    list_insert_node(&clientPrio2, &D_80059738, 2);
    for (;;) {
        receiveMessage(&D_80059738, &msg, 1);
        if (msg == (ChannelMsg *)2) {
            if (gEffectState.unk5 == 0 || D_800458F0 != 0 || (gCameraMotion.unk1C & 4)) {
                func_8022B090();
            }
            if (D_8002D1E0[D_80059738.channelIndex]()) {
                D_80059738.unk2E = 0;
                sendMessage(D_8005901C, D_8002D1C0, 0);
                list_remove_node(&clientPrio1);
                D_80059738.clientRegistered = 0;
            }
            continue;
        }
        if (msg == (ChannelMsg *)3) {
            sendMessage(D_8005901C, D_8002D1C0, 0);
            for (;;) {
                receiveMessage(&D_80059738, &msg, 1);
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
            D_80059738.enabled = 1;
            goto done;
        off:
            D_80059738.enabled = 0;
            goto done;
        start:
            if (D_80059738.enabled) {
                D_80059738.channelIndex = msg->channel;
                if (D_8002D1D0[D_80059738.channelIndex]) {
                    D_8002D1D0[D_80059738.channelIndex](msg);
                }
                if (!D_80059738.clientRegistered) {
                    list_insert_node(&clientPrio1, &D_80059738, 1);
                    D_80059738.clientRegistered = 1;
                }
            }
            goto done;
        stop:
            if (D_80059738.clientRegistered) {
                list_remove_node(&clientPrio1);
                D_80059738.clientRegistered = 0;
            }
            D_80059738.unk2E = 0;
            sendMessage(D_8005901C, D_8002D1C0, 1);
        done:
            ;
        }
        if (msg->reply) {
            sendMessage(msg->reply, 0, 0);
        }
    }
}
