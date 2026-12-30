s32 __osDisableInt(void); s32 __osRestoreInt(s32); s32 unlink_thread_from_queue(s32,void*); s32 enqueue_running_thread_and_switch(void *); s32 func_80117FB8(s32,void*); extern void *D_800285D8; extern void *gRunningThread; typedef struct { unsigned char pad[4]; int priority; int queue; unsigned char pad2[4]; unsigned short state; } ThreadPriorityRecord;

/**
 * Sets a thread's priority (field at +4) with interrupts disabled; a NULL
 * thread means the running thread. When the priority actually changes it
 * is stored, and a non-running thread whose state is not 1 is unlinked
 * from its old scheduler queue (the queue word at +8, via
 * unlink_thread_from_queue) and handed to the scheduler enqueue entry
 * func_80117FB8 to be requeued at the new priority. Afterwards, if the
 * running thread's priority is below the priority of the thread at the
 * head of the scheduler queue rooted at D_800285D8, the running thread is
 * marked state 2 and enqueued-and-switched out in favour of that thread.
 * Interrupts are restored on every path.
 */
void set_thread_priority(void *thread,s32 newPriority) { s32 saveMask; volatile void * volatile *queueRoot; saveMask=__osDisableInt(); if(thread==0) thread=gRunningThread; if(((ThreadPriorityRecord*)thread)->priority!=newPriority) { ((ThreadPriorityRecord*)thread)->priority=newPriority; if(thread!=gRunningThread && ((ThreadPriorityRecord*)thread)->state!=1) { unlink_thread_from_queue(((ThreadPriorityRecord*)thread)->queue,thread); func_80117FB8(((ThreadPriorityRecord*)thread)->queue,thread); } queueRoot=(volatile void * volatile *)&D_800285D8; if(((ThreadPriorityRecord*)gRunningThread)->priority < ((ThreadPriorityRecord*)*queueRoot)->priority) { ((ThreadPriorityRecord*)gRunningThread)->state=2; enqueue_running_thread_and_switch((void *)queueRoot); } } __osRestoreInt(saveMask); }
