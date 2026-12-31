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

void set_current_actor(char *);
void restore_current_actor(void);
s32 force_play_actor_anim(s32, s32);
s32 play_sound_at(void *, s32, s32);
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Make the given actor the current actor, force animation 0xE, and arm
 * its flags (flags44 bits 0x22088, flags48 bit 0x10) while clearing
 * teleportHome. Plays the positional sound at the body position and
 * stores its handle in the actor node; weapon 0x23 additionally sets
 * teleportHome, flags44 bit 0x10000 and copies field5A into fieldA4.
 * Restores the previous current actor before returning.
 */
void start_actor_anim_and_sound(char *actorBody) {
    set_current_actor(actorBody);
    force_play_actor_anim(0xE, 0x64);
    gActor->teleportHome = 0;
    gActor->flags44 |= 0x22088;
    gActor->soundHandle = play_sound_at(gBody->position, 0x7F, -1);
    if (gActor->weaponIndex == 0x23) {
        gActor->teleportHome = 1;
        gActor->flags44 |= 0x10000;
        gActor->fieldA4 = gActor->field5A;
    }
    gActor->flags48 |= 0x10;
    restore_current_actor();
}
