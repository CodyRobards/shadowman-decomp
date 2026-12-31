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

M2C_UNK play_sound_at(s32, M2C_UNK, M2C_UNK);       /* extern */

/**
 * Actor-entry sound trigger: if the entry's actor id is 0xCB, queue a
 * positional sound (id -1, middle argument 0x7F) at the entity's position
 * (entity + 0x24). Called through the actor table, not directly.
 */
void play_sound_for_actor_type_cb(ShadowmanActorEntry *entry) {
    if (entry->actorId == 0xCB) {
        play_sound_at((s32)((s8 *)entry->entity + 0x24), 0x7F, -1);
    }
}
