extern s32 receive_reply_is_zero(void *);
extern s32 sendMessage(void *, void *, s32);
extern s32 receiveMessage(void *, void *, s32);
extern char gSineOnOffState[];
extern char gSaveMenuState[];

typedef struct {
    s32 sp10;
    s32 sp14;
} UnkMsg;

void func_802DAE88(void) {
    UnkMsg msg;
    s32 pad[3];
    s64 sp28[1];

    msg.sp14 = (s32)gSaveMenuState;
    if (receive_reply_is_zero((void *)msg.sp14) != 0) {
        msg.sp10 = 0;
    } else {
        msg.sp10 = 1;
    }
    sendMessage(gSineOnOffState, &msg, 1);
    receiveMessage(gSaveMenuState, sp28, 1);
}

