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
M2C_UNK finish_expired_effect(void *);                      /* extern */

/**
 * Retires a trail/ribbon effect whose life has run out: frees its owned trail buffer block (heap block
 * id at +0xC) if it has one, then finishes the expired effect, which stops its looped sound and moves
 * it to the free list. Called by update_trail_effect when the effect speed reaches zero.
 */
void free_trail_buffer_and_retire_effect(void *effectOwner) {
    s32 trailBufferBlockId;

    trailBufferBlockId = M2C_FIELD(effectOwner, s32 *, 0xC);
    if (trailBufferBlockId != 0) {
        mem_block_free(trailBufferBlockId);
    }
    finish_expired_effect(effectOwner);
}
