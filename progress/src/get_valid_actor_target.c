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

extern void *gActor;

/**
 * Returns the current actor's target object (gActor field at +0x110), or NULL when there is none. If
 * the target's +0x88 sub-object has s16 field +0x16 equal to 0x10, the target is invalid: the +0x110
 * field is cleared and NULL is returned. The caller caches the result in its vertical-speed/target
 * global and chases this object's position.
 */
void *get_valid_actor_target(void) {
    void *target;

    target = M2C_FIELD(gActor, void **, 0x110);
    if ((target != NULL) && (M2C_FIELD(M2C_FIELD(target, void **, 0x88), s16 *, 0x16) == 0x10)) {
        target = NULL;
        M2C_FIELD(gActor, void **, 0x110) = NULL;
    }
    return target;
}

