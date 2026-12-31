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

extern s32 gObjectListHeads;

/**
 * Returns the object list heads word (gObjectListHeads): nonzero once initialize_list_heads has
 * created the heads during level load. Callers use it as a presence/success check and pass its value
 * on when spawning objects, sounds and zone triggers.
 */
s32 get_object_list_heads(void) {
    return gObjectListHeads;
}

