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

extern char gScriptQueueState[];

typedef struct { s32 w[3]; } __repair_words3;
/**
 * Script-command handler (dispatched through the handler table by tick_script_commands, which expects
 * the handler to return the next command): uses the index word at command+4 to pick a 0x18-byte slot
 * in gScriptQueueState, copies the two 3-word vectors at command+8 and command+0x14 into that slot at
 * +8 and +0x14, and returns command+0x20.
 */
void *copy_script_vectors_to_queue_state(void *command) {
    void *slot;
    void *slotAgain;

    slot = (M2C_FIELD(command, s32 *, 4) * 0x18) + gScriptQueueState;
    M2C_FIELD(slot, __repair_words3 *, 0x8) = *(__repair_words3 *) ((s8 *) command + 0x8);
    slotAgain = (M2C_FIELD(command, s32 *, 4) * 0x18) + gScriptQueueState;
    M2C_FIELD(slotAgain, __repair_words3 *, 0x14) = *(__repair_words3 *) ((s8 *) command + 0x14);
    return command + 0x20;
}

