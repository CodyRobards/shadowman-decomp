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

extern ThreadControlBlock *gCurrentThread;

/**
 * Return the currently running thread's control block (gCurrentThread,
 * 0x800285E4, updated by the context-switch path). handle_tlb_page_fault
 * reads the saved cause and badVaddr of the faulting thread through it.
 */
ThreadControlBlock *get_current_thread(void) {
    return gCurrentThread;
}
