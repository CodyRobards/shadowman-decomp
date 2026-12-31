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

M2C_UNK register_spawn_at(s32);                         /* extern */

/**
 * Registers an actor's position as a level spawn point: forwards actor+0x24, the actor's position
 * floats (the x/y/z triplet at offset 0x24 in the spawn-reference layout), to register_spawn_at. The
 * caller's second argument (the spawn arg in $a1) is passed through untouched in its register.
 */
void register_actor_spawn(s32 actor) {
    register_spawn_at(actor + 0x24);
}

