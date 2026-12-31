s32 memBlockAllocZeroed(s32, s32, s32);
void osCreateMesgQueue(void *mq, void *msg, s32 count);
extern u32 gRamSize;
typedef struct { char pad0[0x28]; s32 start; s32 end; char pad30[0x10]; } Entry8021DD60;
extern Entry8021DD60 gRspTasks[];
extern u8 gRspTaskDoneQueueMsgBuffer[];
extern u8 gRspTaskDoneQueue[];

void init_rsp_task_buffer_queue(void) {
    s32 size = 0x8000;

    if (gRamSize > 0x400000U) {
        size = 0x20000;
    }
    {
        s32 p = memBlockAllocZeroed(size, 4, 0);
        gRspTasks[0].start = p;
        p += size;
        gRspTasks[0].end = p;
    }
    gRspTasks[1].start = gRspTasks[0].start;
    gRspTasks[2].start = gRspTasks[0].start;
    gRspTasks[1].end = gRspTasks[0].end;
    gRspTasks[2].end = gRspTasks[0].end;
    osCreateMesgQueue(gRspTaskDoneQueue, gRspTaskDoneQueueMsgBuffer, 3);
}

