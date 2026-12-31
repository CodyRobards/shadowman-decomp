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

M2C_UNK mem_block_free(void *);                         /* extern */
M2C_UNK finish_expired_effect(void *);                      /* extern */

/**
 * Frees an effect's trail-history block (pointer at effect+0xC, if present) via mem_block_free, then calls finish_expired_effect to stop its sound and move it to the free list. Called by update_effect_trail_history when the effect's life timer expires.
 */
void free_effect_trail_and_finish(void *effect) {
    void *trailBlock;

    trailBlock = M2C_FIELD(effect, void **, 0xC);
    if (trailBlock != NULL) {
        mem_block_free(trailBlock);
    }
    finish_expired_effect(effect);
}
