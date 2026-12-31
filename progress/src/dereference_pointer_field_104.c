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

/**
 * Replaces the pointer stored at obj+0x104 with the first word of the object it points to (field =
 * *field). Used by the actor script/state code, often right after setting the actor byte at +0x67; the
 * +0x104 field's exact role is not yet named.
 */
void dereference_pointer_field_104(void *obj) {
    M2C_FIELD(obj, M2C_UNK **, 0x104) = (M2C_UNK *) *M2C_FIELD(obj, M2C_UNK **, 0x104);
}

