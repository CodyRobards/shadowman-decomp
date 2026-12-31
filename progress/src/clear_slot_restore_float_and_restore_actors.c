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

extern f32 gSlotRestoreFloat;

/* Restore mode declared by restore_slot_actors: repopulate both actor slots. */
extern M2C_UNK restore_slot_actors(M2C_UNK);

/**
 * Clears the slot-restore float gSlotRestoreFloat (0x8003B688) to 0.0f, then
 * restores both actor slots with mode 1 via restore_slot_actors. The float's
 * reader has not been found in searched functions; its neighbouring writer
 * loads it from a ROM float constant.
 */
void clear_slot_restore_float_and_restore_actors(void) {
    gSlotRestoreFloat = 0.0f;
    restore_slot_actors(1);
}
