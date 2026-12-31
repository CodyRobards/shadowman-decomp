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

M2C_UNK stop_sound(s32);                         /* extern */
M2C_UNK unlink_active_spawn_node_to_free_list(void *);                      /* extern */

/**
 * Finishes an effect whose remaining life (+0x30) has run out (and whose +0x2C field is not negative):
 * stops its looped sound (handle at +0x1C, if nonzero) and moves the effect node from the active spawn
 * list to the free list.
 */
void finish_expired_effect(void *effect) {
    s32 soundHandle;

    if ((M2C_FIELD(effect, f32 *, 0x30) <= 0.0f) && (M2C_FIELD(effect, f32 *, 0x2C) >= 0.0f)) {
        soundHandle = M2C_FIELD(effect, s32 *, 0x1C);
        if (soundHandle != 0) {
            stop_sound(soundHandle);
        }
        unlink_active_spawn_node_to_free_list(effect);
    }
}

