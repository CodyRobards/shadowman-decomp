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

M2C_UNK spawn_slot_actor(M2C_UNK, M2C_UNK);            /* extern */

/**
 * Script-command helper that spawns two slot actors: actor 0x1D in slot 1, then actor 7 in slot 0
 * (spawn_slot_actor takes actorId, slot).
 */
void spawn_actors_0x1d_in_slot1_and_7_in_slot0(void) {
    spawn_slot_actor(0x1D, 1);
    spawn_slot_actor(7, 0);
}

