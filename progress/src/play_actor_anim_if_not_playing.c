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

s32 play_actor_anim();
extern void *gActor;

/**
 * Play the given actor animation unless one is already playing: reads the current animation id from
 * the current actor (gActor+0x10C, +4) and calls play_actor_anim(anim, animParam) only when it differs
 * from anim and from both alternate ids altAnim1/altAnim2 (callers pass the same id twice, or a paired
 * animation such as 4/0x13, with animParam 0x4B).
 */
void play_actor_anim_if_not_playing(s32 anim, s32 altAnim1, s32 altAnim2, s32 animParam) {
    s16 currentAnim;

    currentAnim = M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s16 *, 4);
    if ((currentAnim != anim) && (currentAnim != altAnim1) && (currentAnim != altAnim2)) {
        play_actor_anim(anim, animParam);
    }
}

