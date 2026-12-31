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

M2C_UNK play_sound_at(s32, M2C_UNK, M2C_UNK);       /* extern */

/**
 * Plays sound 0x10D at the position pointed to by the field at offset 0x24 of the object referenced at
 * offset 8 of its argument (called through a table, presumably as an object callback).
 */
void play_sound_at_object_position(void *object) {
    play_sound_at(M2C_FIELD(object, s32 *, 8) + 0x24, 0x7F, 0x10D);
}

