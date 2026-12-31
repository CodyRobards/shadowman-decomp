/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK play_sound(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK set_flag(M2C_UNK);                     /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */
extern f32 gFrameDelta;

/**
 * Yaw-turn behaviour for a puzzle object: state (+0x6C on the actor at holder+8) 0 saves the actor's
 * yaw (+0x1C) and waits, or jumps it by a fixed step and finishes if flag 0x61 is already set; state 1
 * waits for the actor's +0x7A gate word to become 1, then sets flag 0x61 and plays sound 0x1C1 at the
 * actor's position; state 2 advances the turn offset by gFrameDelta * rate, clamped to the maximum,
 * writing yaw = saved yaw + offset until done (state 3).
 */
void update_yaw_turn_object(void *holder) {
    f32 turnOffset;
    f32 maxTurnOffset;
    s32 stateId;
    void *state;
    void *actor;

    actor = M2C_FIELD(holder, void **, 8);
    state = M2C_FIELD(actor, void **, 0x6C);
    stateId = M2C_FIELD(state, s32 *, 0);
    switch (stateId) {                              /* irregular */
    case 0:
        if (flag_is_set(0x61) != 0) {
            M2C_FIELD(actor, f32 *, 0x1C) = (f32) (M2C_FIELD(actor, f32 *, 0x1C) + *(f32 *)0x2037BC);
            M2C_FIELD(state, s32 *, 0) = 3;
            return;
        }
        M2C_FIELD(state, f32 *, 4) = (f32) M2C_FIELD(actor, f32 *, 0x1C);
        M2C_FIELD(state, s32 *, 0) = 1;
        M2C_FIELD(actor, s16 *, 0x7A) = 0;
        return;
    case 1:
        if (M2C_FIELD(actor, s16 *, 0x7A) == stateId) {
            set_flag(0x61);
            M2C_FIELD(state, f32 *, 8) = 0.0f;
            M2C_FIELD(state, s32 *, 0) = 2;
            play_sound(0x1C1, actor + 0x24, 0);
            return;
        }
        return;
    case 2:
        turnOffset = M2C_FIELD(state, f32 *, 8) + (gFrameDelta * *(f32 *)0x2037C0);
        maxTurnOffset = *(f32 *)0x2037C4;
        M2C_FIELD(state, f32 *, 8) = turnOffset;
        if (maxTurnOffset < turnOffset) {
            M2C_FIELD(state, f32 *, 8) = maxTurnOffset;
            M2C_FIELD(state, s32 *, 0) = 3;
        }
        M2C_FIELD(actor, f32 *, 0x1C) = (f32) (M2C_FIELD(state, f32 *, 4) + M2C_FIELD(state, f32 *, 8));
        break;
    }
}

