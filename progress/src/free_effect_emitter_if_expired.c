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

M2C_UNK mem_block_free(s32);                         /* extern */
M2C_UNK return_particle_to_free_list(void *);                      /* extern */

/**
 * Retires a pooled effect particle/emitter once expired: if its timer at +0x54 has run down (<= 0) and
 * the timer at +0x50 is non-negative, frees the memory block it owns at +0x44 (if any) with
 * mem_block_free, then unlinks it from the active particle list onto the free list. Callers that force
 * expiry zero both timers first.
 */
void free_effect_emitter_if_expired(void *emitter) {
    s32 ownedBlock;

    if ((M2C_FIELD(emitter, f32 *, 0x54) <= 0.0f) && (M2C_FIELD(emitter, f32 *, 0x50) >= 0.0f)) {
        ownedBlock = M2C_FIELD(emitter, s32 *, 0x44);
        if (ownedBlock != 0) {
            mem_block_free(ownedBlock);
        }
        return_particle_to_free_list(emitter);
    }
}

