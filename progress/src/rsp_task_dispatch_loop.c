extern s32 gRspTaskQueue;
void rsp_task_on_tick_message(void);
void handle_rsp_shutdown_message(void);
void finish_or_requeue_yielded_sp_task(void);
void finish_current_sp_task(void);
void queue_sp_task_descriptor(void *);
void start_next_sp_task(void);
s32 receive_message(void *, void **, s32);

/**
 * The RSP task thread's main loop: it blocks receiving messages from
 * gRspTaskQueue and dispatches on the message value (0, 1, 2 and 3 go to
 * their dedicated handlers; any other value is treated as an SP task
 * descriptor and queued by queue_sp_task_descriptor). After handling each message it
 * calls start_next_sp_task to dequeue and start the next SP task.
 */
void rsp_task_dispatch_loop(void) {
    void *message;

    for (;;) {
        receive_message(&gRspTaskQueue, &message, 1);
        switch ((s32)message) {
        case 1: finish_or_requeue_yielded_sp_task(); break;
        case 0: finish_current_sp_task(); break;
        case 2: rsp_task_on_tick_message(); break;
        case 3: handle_rsp_shutdown_message(); break;
        default: queue_sp_task_descriptor(message); break;
        }
        start_next_sp_task();
    }
}
