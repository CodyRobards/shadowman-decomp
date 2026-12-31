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

M2C_UNK for_each_flagged_object(M2C_UNK *);                   /* extern */
extern M2C_UNK D_2A7B60;
extern void *gCurEffectClass;

/**
 * Effect-class gate for one object: indexes the current effect-class
 * table (entries of 0x50 bytes at *(gCurEffectClass + 8)) by the
 * object's word at +0x44, and if that entry's byte at +0x30 has bit 4
 * (value 4) set, walks the flagged objects via for_each_flagged_object
 * with the fixed callback at D_2A7B60 (check_effect_point_contact).
 * Called through a callback table; neighbouring helpers gate on other
 * bits of the same entry byte.
 */
void for_each_flagged_object_if_effect_class_flag4_set(void *object) {
char *__repair_addr;

__repair_addr = (char *)(((M2C_FIELD(object, s32 *, 0x44) * 0x50) + M2C_FIELD(gCurEffectClass, s32 *, 8)));

    if (M2C_FIELD(__repair_addr, u8 *, 0x30) & 4) {
        for_each_flagged_object(&D_2A7B60);
    }
}
