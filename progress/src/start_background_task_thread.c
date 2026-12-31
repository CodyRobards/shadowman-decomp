/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 create_thread(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK osCreateMesgQueue(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_2225D8;
extern s32 gBackgroundLoaderThreadId;
extern M2C_UNK gTimerDelayQueueBuffer;
extern M2C_UNK gTimerDelayQueue;

/**
 * Boot-time setup (from init_game_systems): create the one-slot timer message queue gTimerDelayQueue
 * over gTimerDelayQueueBuffer — the queue delay_for_seconds arms its one-shot timer on and blocks on —
 * then create and start the background task thread (entry background_task_thread_loop at D_2225D8,
 * stack 0x200 words, priority 0x73, id 0xB), storing its control block in gBackgroundLoaderThreadId.
 * The thread loop creates its own separate task queue when it runs.
 */
void start_background_task_thread(void) {
    osCreateMesgQueue(&gTimerDelayQueue, &gTimerDelayQueueBuffer, 1);
    gBackgroundLoaderThreadId = create_thread(&D_2225D8, 0x200, 0x73, 0xB);
}

