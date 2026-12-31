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

M2C_UNK set_current_actor();                            /* extern */
M2C_UNK restore_current_actor(void *);                      /* extern */
extern M2C_UNK gObjectTypeTable;
extern void *gActor;
extern s32 gDetachedSlot0Actor;

/**
 * Makes the given body object (passed in $a0 to set_current_actor) the current actor, publishes it at
 * gObjectTypeTable+0x44 together with the actor word at +0x10C at +0x48, sets bit 0x80 of the actor's
 * flags at +0x44, restores the previous current actor, and clears the detached slot-0 actor
 * (gDetachedSlot0Actor).
 */
void activate_body_object_at_type_slot44(s32 bodyObject) {
    M2C_UNK *objectTypeTable;
    do { set_current_actor(); } while (0);
    objectTypeTable = &gObjectTypeTable;
    M2C_FIELD(objectTypeTable, s32 *, 0x44) = bodyObject;
    M2C_FIELD(objectTypeTable, s32 *, 0x48) = (s32) M2C_FIELD(gActor, s32 *, 0x10C);
    M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x80);
    restore_current_actor(gActor);
    gDetachedSlot0Actor = 0;
}

