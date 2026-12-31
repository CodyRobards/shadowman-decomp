/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK play_sound(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK send_nearby_actors_to_node(void *, f32);             /* extern */
M2C_UNK register_actor_spawn(void *, M2C_UNK);             /* extern */
extern f32 gFrameDelta;

typedef struct { s32 w[3]; } __repair_words3;
/* Rise state pointed to by the actor at +0x6C: phase 0..3, two saved
 * positions at +4 (restored in phase 3) and +0x10 (restored in phase 1),
 * target height at +8, rise step at +0x1C. */
typedef struct { s32 phase; s32 f4; u8 pad_8[0x4]; s32 fC; s32 f10; u8 pad_14[0x4]; s32 f18; s32 riseStep; } ActorRiseState;
/**
 * Per-frame actor rise state machine (phases 0-3), called through the actor update table. Phase 0
 * saves the actor position and computes a target height and rise step; phase 1 restores the starting
 * position and registers the spawn; phase 2 raises the second position component toward the target,
 * clamps, and plays sound 0x1CE; phase 3 restores the saved position. In phases other than 1 it
 * forwards nearby actors to this node's position (40000-unit range).
 */
void update_actor_rise_state(void *entry) {
    s32 __repair_store_0;
    s32 __repair_store_1;
    s32 __repair_store_2;
    s32 __repair_store_3;
    s32 __repair_store_4;
    s32 __repair_store_5;
    f32 currentHeight;
    f32 targetHeight;
f32 __repair_temp_fv1_1;
    s32 phase;
    void *riseState;
    void *actor;

    actor = M2C_FIELD(entry, void **, 8);
    riseState = M2C_FIELD(actor, void **, 0x6C);
    if (((ActorRiseState *) riseState)->phase != 1) {
        send_nearby_actors_to_node(actor, 40000.0f);
    }
    phase = ((ActorRiseState *) riseState)->phase;
    if (phase == 1) goto state1;
    if (phase == 0) goto state0;
    if (phase == 2) goto state2;
    if (phase == 3) goto state3;
    return;
state0:
    /* Save the actor position twice, then aim for the stored height plus
     * ((u16 at actor's +0x64 object +0x12) >> 1) * 3, and derive the rise
     * step per second from the height at +0x14. */
    *(__repair_words3 *)((s8 *)riseState + 4) = M2C_FIELD(actor, __repair_words3 *, 0x24);
    *(__repair_words3 *)((s8 *)riseState + 0x10) = M2C_FIELD(actor, __repair_words3 *, 0x24);
    targetHeight = M2C_FIELD(riseState, f32 *, 8) + (f32) (((u16) M2C_FIELD(M2C_FIELD(actor, void **, 0x64), u16 *, 0x12) >> 1) * 3);
    ((ActorRiseState *) riseState)->phase = 1;
    M2C_FIELD(riseState, f32 *, 8) = targetHeight;
    ((ActorRiseState *) riseState)->riseStep = (s32) ((targetHeight - M2C_FIELD(riseState, f32 *, 0x14)) * *(f32 *)0x2031E4);
    if (M2C_FIELD(actor, s16 *, 0x7A) == 0x7F) ((ActorRiseState *) riseState)->phase = 3;
    return;
state1:
    /* Restore the second saved position; when the actor's s16 at +0x7A
     * matches the current phase, register the spawn and start rising. */
    M2C_FIELD(actor, __repair_words3 *, 0x24) = *(__repair_words3 *) ((s8 *) riseState + 0x10);
    if (M2C_FIELD(actor, s16 *, 0x7A) == phase) {
        register_actor_spawn(actor, 0x7F);
        ((ActorRiseState *) riseState)->phase = 2;
        play_sound(-1, actor + 0x24, 0);
    }
    return;
state2:
    /* Raise the actor's second position component by riseStep * frame
     * delta; on reaching the target height, clamp and play sound 0x1CE. */
    __repair_temp_fv1_1 = M2C_FIELD(actor, f32 *, 0x28) + ((f32) ((ActorRiseState *) riseState)->riseStep * gFrameDelta);
    M2C_FIELD(actor, f32 *, 0x28) = __repair_temp_fv1_1;
    currentHeight = M2C_FIELD(riseState, f32 *, 8);
    if (currentHeight <= __repair_temp_fv1_1) {
        M2C_FIELD(actor, f32 *, 0x28) = currentHeight;
        ((ActorRiseState *) riseState)->phase = 3;
        play_sound(0x1CE, actor + 0x24, 0);
    }
    return;
state3:
    /* Rise finished: restore the first saved position. */
    M2C_FIELD(actor, __repair_words3 *, 0x24) = *(__repair_words3 *) ((s8 *) riseState + 0x4);
}
