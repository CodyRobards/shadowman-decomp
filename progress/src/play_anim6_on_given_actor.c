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
extern void *gActor;

/**
 * Make the actor belonging to body current, set bit 0x10 of its flags at +0x48 and bits 0x22088 of its
 * flags at +0x44, force-play animation 6 (argument 0x4B) on it, then restore the previously current
 * actor.
 */
void play_anim6_on_given_actor(s8 *body) {
    set_current_actor(body);
    M2C_FIELD(gActor, s32 *, 0x48) = (s32) (M2C_FIELD(gActor, s32 *, 0x48) | 0x10);
    M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x22088);
    force_play_actor_anim(6, 0x4B);
    restore_current_actor();
}
