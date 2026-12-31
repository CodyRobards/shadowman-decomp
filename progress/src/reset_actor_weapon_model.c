/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK apply_weapon_model(M2C_UNK);                     /* extern */
extern void *gActor;

/**
 * Clears bit 16 of the current actor's flags44, applies weapon model
 * 0x20 via apply_weapon_model, and clears teleportHome so the next
 * teleport lands at a random spot instead of the saved home position.
 */
void reset_actor_weapon_model(void) {
    ((ShadowmanActorNode *)gActor)->flags44 &= 0xFFFEFFFF;
    apply_weapon_model(0x20);
    ((ShadowmanActorNode *)gActor)->teleportHome = 0;
}
