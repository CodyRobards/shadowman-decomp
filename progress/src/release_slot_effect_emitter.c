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

s32 free_effect_emitter_if_expired();
extern char gEffectState[];

/**
 * Releases the effect emitter assigned to actor slot `slot` (pointer at gEffectState+0x38+slot*4):
 * zeroes its +0x54 timer to force expiry, calls free_effect_emitter_if_expired, then clears the slot's
 * emitter pointer. set_slot_actor calls this before replacing or clearing a slot's actor.
 */
void release_slot_effect_emitter(s32 slot) {
    char *effectStateBase;
    void *emitter;
    void *slotEmitterPtr;

    effectStateBase = gEffectState;
    slotEmitterPtr = (slot * 4) + effectStateBase;
    emitter = M2C_FIELD(slotEmitterPtr, void **, 0x38);
    if (emitter != NULL) {
        M2C_FIELD(emitter, s32 *, 0x54) = 0;
        free_effect_emitter_if_expired(emitter);
        M2C_FIELD(slotEmitterPtr, void **, 0x38) = NULL;
    }
}

