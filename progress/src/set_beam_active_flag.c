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

extern s8 gBeamActiveFlag;

/**
 * Sets gBeamActiveFlag to 1, signalling the beam actor (update_beam_actor_state) to fire: finish its
 * state, set the level flag and play the beam sound. Reached through a pointer/table;
 * trigger_target_camera clears the flag for target actor 0x220.
 */
void set_beam_active_flag(void) {
    gBeamActiveFlag = 1;
}

