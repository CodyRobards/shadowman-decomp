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

f32 trace_floor_height(s32, s32, s32);                   /* extern */
extern void *gBody;
extern void *gActor;

/**
 * Sets the current actor's airborne flag (bit 0x40000 at actor+0x44) when the actor is not already
 * flagged, a flag at its +0x10C sub-object (+0x1C, bit 0x40) is clear, and tracing the floor height at
 * the body position differs from the ROM sentinel at 0x214140.
 */
void update_actor_airborne_flag(void) {
    void **actorSlot;
    actorSlot = &gActor;
    if (!(M2C_FIELD(M2C_FIELD((*actorSlot), void **, 0x10C), u16 *, 0x1C) & 0x40) && !(M2C_FIELD((*actorSlot), s32 *, 0x44) & 0x40000) && (trace_floor_height(M2C_FIELD(gBody, s32 *, 0x24), M2C_FIELD(gBody, s32 *, 0x28), M2C_FIELD(gBody, s32 *, 0x2C)) != *(f32 *)0x214140)) {
        M2C_FIELD((*actorSlot), s32 *, 0x44) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x44) | 0x40000);
    }
}

