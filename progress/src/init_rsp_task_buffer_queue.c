s32 mem_block_alloc_zeroed(s32, s32, s32);
void osCreateMesgQueue(void *mq, void *msg, s32 count);
extern u32 gRamSize;
typedef struct { char pad0[0x28]; s32 start; s32 end; char pad30[0x10]; } Entry8021DD60;
extern Entry8021DD60 gRspTasks[];
extern u8 gRspTaskDoneQueueMsgBuffer[];
extern u8 gRspTaskDoneQueue[];

/**
 * During boot, allocates the zeroed buffer shared by the three RSP task slots (0x8000 bytes, or
 * 0x20000 when RAM is larger than 4 MB), records its start/end in each slot, and creates the RSP
 * task-done message queue with 3 message slots.
 */
void init_rsp_task_buffer_queue(void) {
    s32 bufferSize = 0x8000;

    if (gRamSize > 0x400000U) {
        bufferSize = 0x20000;
    }
    {
        s32 bufferStart = mem_block_alloc_zeroed(bufferSize, 4, 0);
        gRspTasks[0].start = bufferStart;
        bufferStart += bufferSize;
        gRspTasks[0].end = bufferStart;
    }
    gRspTasks[1].start = gRspTasks[0].start;
    gRspTasks[2].start = gRspTasks[0].start;
    gRspTasks[1].end = gRspTasks[0].end;
    gRspTasks[2].end = gRspTasks[0].end;
    osCreateMesgQueue(gRspTaskDoneQueue, gRspTaskDoneQueueMsgBuffer, 3);
}

