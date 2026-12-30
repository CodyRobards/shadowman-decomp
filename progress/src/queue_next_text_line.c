s32 find_wrapped_text_line_length();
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
    gTextLineQueue[gTextLineQueueCurrentIndex].d = find_wrapped_text_line_length(&gTextLineQueue[gTextLineQueueCurrentIndex], arg1, old);
}

