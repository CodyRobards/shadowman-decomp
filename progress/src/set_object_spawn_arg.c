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

void set_level_spawn_arg_at(f32 *pos, s32 spawnArg);                         /* extern */

/**
 * Sets the level spawn arg for the spawn record at the object's position.
 * The object's world position (a float triple at +0x24) is the place the
 * level spawn record is matched by; spawnArg is forwarded unchanged to
 * set_level_spawn_arg_at.
 */
void set_object_spawn_arg(void *object, s32 spawnArg) {
    set_level_spawn_arg_at((f32 *)((u8 *)object + 0x24), spawnArg);
}
