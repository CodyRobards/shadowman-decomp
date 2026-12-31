/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK reset_text_line_queue();                            /* extern */
extern s32 gCurrentTextEntryIndex;

/**
 * Table-dispatched text step: sets the current text entry index to -1 (none), clears the queued text
 * lines via reset_text_line_queue, and returns the next step address (stepAddress + 4).
 */
s32 reset_text_queue_step(s32 stepAddress) {
    gCurrentTextEntryIndex = -1;
    reset_text_line_queue();
    return stepAddress + 4;
}

