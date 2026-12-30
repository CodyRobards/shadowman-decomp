s32 func_802D5D18();
struct E { int a; int b; int c; int d; };
extern struct E gTextLineQueue[];
extern s32 gTextLineQueueDrawIndex;
extern s32 gTextLineQueueCurrentIndex;

void queue_next_text_line(s32 arg0, s32 arg1) {
    s32 old;
    gTextLineQueueCurrentIndex = (gTextLineQueueCurrentIndex + 1) % 4;
    old = gTextLineQueueDrawIndex;
    gTextLineQueueDrawIndex = (old + 1) % 4;
    gTextLineQueue[gTextLineQueueCurrentIndex].a = arg1;
    gTextLineQueue[gTextLineQueueCurrentIndex].b = arg0;
    gTextLineQueue[gTextLineQueueCurrentIndex].c = 0;
    gTextLineQueue[gTextLineQueueCurrentIndex].d = func_802D5D18(&gTextLineQueue[gTextLineQueueCurrentIndex], arg1, old);
}

