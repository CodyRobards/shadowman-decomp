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
 * Sets the current actor's (gActor) state id at +0x3B unless flags at +0x44 have bit 0x10000000 set.
 * On a state change it clears the byte at +0x3E and sets +0x3D to 0x28; it always resets the float at
 * +0x6C to the ROM constant at 0x213F40 and clears bit 0x400 of the +0x44 flags. The M2C_FIELD
 * accesses (and their reload of gActor) are kept for the match; see SetActorStateActor in the header
 * for field names.
 */
void set_actor_state(u8 newState) {
    void **actorSlot;
    actorSlot = &gActor;
    if (!(M2C_FIELD((*actorSlot), s32 *, 0x44) & 0x10000000)) {
        if (M2C_FIELD((*actorSlot), u8 *, 0x3B) != (newState & 0xFF)) {
            M2C_FIELD((*actorSlot), s8 *, 0x3E) = 0;
            M2C_FIELD((*actorSlot), s8 *, 0x3D) = 0x28;
        }
        M2C_FIELD((*actorSlot), u8 *, 0x3B) = newState;
        M2C_FIELD((*actorSlot), f32 *, 0x6C) = (f32) *(f32 *)0x213F40;
        M2C_FIELD((*actorSlot), s32 *, 0x44) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x44) & ~0x400);
    }
}

