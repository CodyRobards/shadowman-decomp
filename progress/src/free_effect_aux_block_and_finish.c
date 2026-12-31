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
 * Frees an effect's owned auxiliary heap block (pointer at effect+0xC, if
 * present) via mem_block_free, then calls finish_expired_effect, which stops
 * its looped sound and moves it to the free list once its life has run out.
 * One of several identical per-subtype expiry helpers (free_effect,
 * free_effect_trail_and_finish, ...); this copy has no direct caller in the
 * disassembly, so it is reached through a pointer or table.
 */
void free_effect_aux_block_and_finish(EffectTickOwner *effect) {
    void *ownedBlock;

    ownedBlock = effect->ownedBlock;
    if (ownedBlock != NULL) {
        mem_block_free(ownedBlock);
    }
    finish_expired_effect(effect);
}
