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

void set_current_actor(char *); /* matched callee */
void restore_current_actor(void); /* matched callee */
s32 force_play_actor_anim(s32, s32); /* matched callee */

typedef struct Actor {
    u8 pad00[0x44];
    s32 flags;  /* +0x44 */
    s32 flags2; /* +0x48 */
} Actor;

extern Actor *gActor;

/**
 * Table-dispatched actor callback (no direct callers).
 * Binds actorBody as the current actor, sets flag bits 0x20080 in the
 * actor's first flag word (+0x44) and clears bit 0x40 in the second
 * (+0x48) -- the same flag setup start_actor_weapon_attack performs --
 * then force-plays animation 0x12 and restores the previous actor.
 */
void actor_start_anim12(s8 *actorBody) {
    set_current_actor(actorBody);
    gActor->flags |= 0x20080;
    gActor->flags2 &= ~0x40;
    force_play_actor_anim(0x12, 0);
    restore_current_actor();
}
