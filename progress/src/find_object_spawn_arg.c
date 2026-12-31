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

s32 find_level_spawn_arg(f32 *pos);                         /* extern */

/**
 * Looks up the spawn argument for an object by its position: passes the object's position field
 * (object+0x24, where the float position triple lives) to find_level_spawn_arg, which scans this
 * level's spawn records for a record of the level's remapped type whose object position plus record
 * offset equals that position, and returns its arg byte, or -1 if none matches. Callers use the result
 * to decide how to spawn/retire the object.
 */
s32 find_object_spawn_arg(char *object) {
    return find_level_spawn_arg((f32 *)(object + 0x24));
}
