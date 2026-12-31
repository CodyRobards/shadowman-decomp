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

M2C_UNK set_thread_priority(s32, M2C_UNK);                /* extern */
M2C_UNK resume_thread(s32);                         /* extern */
M2C_UNK stop_thread(s32);                         /* extern */
extern s32 gBackgroundLoaderThreadId;

/**
 * Spun on while a model is still loading (state 3), by wait_for_pending_model_loads and
 * set_active_model mode 1, to give the background loader thread (gBackgroundLoaderThreadId) slices of
 * the CPU: it stops the thread, sets its priority to 0x76 and resumes it, then stops it again,
 * restores its creation priority 0x73 and resumes it.
 */
void pump_background_thread(void) {
    s32 *backgroundThreadId;
    backgroundThreadId = &gBackgroundLoaderThreadId;
    stop_thread((*backgroundThreadId));
    set_thread_priority((*backgroundThreadId), 0x76);
    resume_thread((*backgroundThreadId));
    stop_thread((*backgroundThreadId));
    set_thread_priority((*backgroundThreadId), 0x73);
    resume_thread((*backgroundThreadId));
}

