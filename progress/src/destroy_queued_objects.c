typedef struct N { struct N *next; } N;
void func_8025BF58(void *);
extern s32 gFrameCounters[];
extern N *gDestroyQueueCurrentHead;
extern N *gDestroyQueueNextHead;

void destroy_queued_objects(void) {
    N *node;
    N *cur;
    N *first;

    if (gFrameCounters[1] != 0) {
        node = gDestroyQueueCurrentHead;
        if ((cur = node->next) != 0) {
            for (node = cur; node->next != 0; node = first) {
                cur = node;
                first = cur->next;
                func_8025BF58(cur);
            }
        }
        node = gDestroyQueueCurrentHead;
        gDestroyQueueCurrentHead = gDestroyQueueNextHead;
        gDestroyQueueNextHead = node;
    }
}

