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

M2C_UNK place_actor7_in_slot_if_present(M2C_UNK);                     /* extern */

/**
 * Places actor 7 into actor slot 0 if a type-7 menu entry exists, by calling
 * place_actor7_in_slot_if_present(0); if slot 1 already holds actor 7 it starts camera motion instead.
 */
void place_actor7_in_slot0_if_present(void) {
    place_actor7_in_slot_if_present(0);
}

