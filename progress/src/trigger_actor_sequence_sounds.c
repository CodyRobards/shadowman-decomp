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

M2C_UNK queue_sound(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK play_sound(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK advance_actor_sequence();                            /* extern */
M2C_UNK dispatch_flagged_object_callbacks(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK set_flag(M2C_UNK);                     /* extern */
extern M2C_UNK D_248C7C;

/**
 * One-shot actor trigger dispatched through a table: if the s16 at object+0x7A is 1, it advances the
 * actor sequence (advance_actor_sequence), dispatches callback type 2 with D_00248C7C, queues sound
 * 0x1D and plays sounds at object+0x24, sets flag 0xA7, then consumes the trigger by storing 0x7F to
 * object+0x7A. No direct callers are known.
 */
void trigger_actor_sequence_sounds(void *step) {
    void *objectPos;
    void *triggerObject;

    triggerObject = M2C_FIELD(step, void **, 8);
    if (M2C_FIELD(triggerObject, s16 *, 0x7A) == 1) {
        objectPos = triggerObject + 0x24;
        advance_actor_sequence();
        dispatch_flagged_object_callbacks(2, &D_248C7C);
        queue_sound(0x1D, 0x3F, 0x7FFF);
        play_sound(-1, objectPos, 0);
        play_sound(0x165, objectPos, 0);
        set_flag(0xA7);
        M2C_FIELD(triggerObject, s16 *, 0x7A) = 0x7F;
    }
}

