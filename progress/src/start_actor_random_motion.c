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

s32 random_next(void);                          /* extern */
M2C_UNK start_motion(s32, void *, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK update_actor_airborne_flag();                            /* extern */
extern M2C_UNK D_80034660;
extern s32 gBody;
extern void *gActor;

/**
 * Updates the current actor's airborne flag, then resets its motion state (at actor+0x10C): points
 * motionData (+0x34) at D_80034660 and clears the three motion-slot s16s at +0/+2/+4 to -1. Finally
 * starts motion 9 on gBody with a random duration of ((random_next() & 7) + 1) * 10 frames. Called from
 * actor_play_forced_anim_and_maybe_random_motion.
 */
void start_actor_random_motion(void) {
    void **actorSlot;
    update_actor_airborne_flag();
    actorSlot = &gActor;
    M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), M2C_UNK **, 0x34) = &D_80034660;
    M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s16 *, 4) = -1;
    M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s16 *, 2) = -1;
    M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s16 *, 0) = -1;
    start_motion(gBody, M2C_FIELD(gActor, void **, 0x10C), 9, ((random_next() & 7) + 1) * 0xA, 0xA, 2);
}

